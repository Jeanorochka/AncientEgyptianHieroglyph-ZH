#include "Engine.h"
#include <QCoreApplication>
#include <QDebug>
#include <QSet>

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    Engine e;
    if (argc > 1) {
        for (auto s : app.arguments().mid(1))
            qInfo().noquote() << s << e.translate(s, "auto");
        return 0;
    }
    int checks = 0, failed = 0;
    auto expect = [&](bool ok, const QString &label) {
        ++checks;
        if (!ok) {
            ++failed;
            qCritical().noquote() << "FAIL" << label;
        }
    };
    auto tr = [&](QString s) { return e.translate(s, "auto"); };
    auto eq = [&](QString s, QString expected, QString field = "output") {
        QString actual = tr(s).value(field).toString();
        expect(actual == expected, s + " [" + field + "] expected " + expected + ", got " + actual);
    };
    for (const auto &pair : QList<QPair<QString, QString>>{
             {"我的名字", "𓂋𓈖𓀀"},          {"你的名字", "𓂋𓈖𓎡"},       {"他的房子", "𓉐𓆑"},
             {"她的房子", "𓉐𓋴"},           {"我们的名字", "𓂋𓈖𓈖𓏥"},    {"你们的名字", "𓂋𓈖𓍿𓈖𓏥"},
             {"他们的名字", "𓂋𓈖𓋴𓈖𓏥"},      {"她的母亲", "𓅐𓏏𓋴"},       {"父亲的名字", "𓂋𓈖𓇋𓏏"},
             {"我的父亲的名字", "𓂋𓈖𓇋𓏏𓀀"},  {"这个名字", "𓂋𓈖𓊪𓈖"},      {"那个女儿", "𓅭𓏏𓏏𓆑"},
             {"美丽的女儿", "𓅭𓏏𓄤𓆑𓂋𓏏"},     {"我是你的父亲", "𓏌𓎡𓇋𓏏𓎡"}, {"你叫什么名字？", "𓊪𓏏𓂋𓂋𓈖𓎡？"},
             {"我的名字是阿蒙", "𓇋𓅓𓈖𓂋𓈖𓀀"}, {"我在房子里", "𓇋𓅱𓀀𓅓𓉐"},   {"她有房子", "𓇋𓅱𓈖𓋴𓉐"},
             {"我爱你", "𓌸𓂋𓀁𓀀𓍿𓅱"},         {"他吃面包", "𓃹𓈖𓅓𓀁𓆑𓏏"}}) {
        eq(pair.first, pair.second);
        eq(pair.second, pair.first);
    }
    eq("我的名字", "rn=i", "transliteration");
    eq("在房子里", "𓅓𓉐");
    eq("𓅓𓉐", "在房子里");
    eq("在房子上面", "𓁷𓏤𓉐");
    eq("我的名字叫安娜", "⟦安娜⟧𓂋𓈖𓀀");
    eq("我的名字叫阿蒙", "𓇋𓅓𓈖𓂋𓈖𓀀");
    eq("我的名字是", "⟦…⟧𓂋𓈖𓀀");
    eq("我的好朋友", "𓋴𓅓𓂋𓀀𓄤𓆑𓂋");
    eq("她的美丽的女儿", "𓅭𓏏𓋴𓄤𓆑𓂋𓏏");
    eq("𓅭𓏏𓋴𓄤𓆑𓂋𓏏", "她的美丽的女儿");
    eq("我 的 名字", "𓂋𓈖𓀀");
    eq("𓂋𓐰𓈖𓁐", "我的名字");
    eq("𓂋𓈖𓇋", "我的名字");
    eq("你們的名字", "𓂋𓈖𓍿𓈖𓏥");
    eq("你們的名稱", "𓂋𓈖𓍿𓈖𓏥");
    eq("我的父親的名字", "𓂋𓈖𓇋𓏏𓀀");
    eq("我的姓名", "𓂋𓈖𓀀");
    eq("我妈妈", "𓅐𓏏𓀀");
    eq("我的名字是安娜", "⟦安娜⟧𓂋𓈖𓀀");
    eq("我的名字，\n他的房子！", "𓂋𓈖𓀀，\n𓉐𓆑！");
    eq("𓀁", "〔A002〕");
    eq("我", "𓏌𓎡");
    eq("🧭", "⟦🧭⟧");
    eq("", "");
    eq("  ", "");
    eq("𓋴𓈖", "兄弟");
    auto tokens = tr("𓋴𓈖")["tokens"].toList();
    expect(!tokens.isEmpty() && tokens.first().toMap()["alternatives"].toString().contains("他们"),
           "ambiguity preserved");
    expect(e.search("我的名字", 1).value(0).toMap()["reading"] == "rn=i", "phrase details");
    expect(e.search("國王", 1).value(0).toMap()["zh"] == "国王", "traditional search");
    for (const auto &key : {"A1", "a001", "U+13000"})
        expect(e.search(key, 1).value(0).toMap()["glyph"] == "𓀀", key);
    expect(e.search("rn", 1).value(0).toMap()["zh"] == "名字", "transliteration search");
    expect(e.translate("我的名字", "egy")["unknown"].toInt() > 0, "manual direction");
    QSet<QString> signs;
    for (const auto &entry : e.dictionary()) {
        if (entry.sign())
            signs.insert(entry.code);
        expect(!entry.glyph.isEmpty() && !entry.zh.isEmpty(), entry.zh);
        expect(e.simplified(entry.zh) == entry.zh, entry.zh);
        expect(e.simplified(entry.note) == entry.note, entry.note);
        for (const auto &alias : entry.aliases)
            expect(e.simplified(alias) == alias, entry.zh + " / " + alias);
    }
    expect(signs.size() == 1072, "sign coverage");
    expect(tr(QString("🧭").repeated(2048))["unknown"].toInt() == 2048, "scalar boundaries");
    qInfo() << e.count() << "rows," << checks << "checks," << failed << "failed.";
    return failed ? 1 : 0;
}
