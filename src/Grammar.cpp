#include "Engine.h"
#include <QSet>
#include <algorithm>

namespace {
// First variant is used for generation. The alternatives are recognized on input.
// See docs/grammar.md for scope, conventions and references.
struct Person {
    QString zh, suffix, ending, independent, reading;
    QStringList names, variants;
};
const QList<Person> people{{"我", "𓀀", "i", "𓏌𓎡", "ink", {}, {"𓇋", "𓁐"}},
                           {"你", "𓎡", "k", "𓈖𓏏𓎡", "ntk", {"您"}, {}},
                           {"你", "𓍿", "ṯ", "𓈖𓏏𓍿", "ntṯ", {"妳"}, {}},
                           {"他", "𓆑", "f", "𓈖𓏏𓆑", "ntf", {}, {}},
                           {"她", "𓋴", "s", "𓈖𓏏𓋴", "nts", {}, {"𓊃"}},
                           {"我们", "𓈖𓏥", "n", "𓇋𓏌𓈖𓏥", "inn", {"咱们"}, {}},
                           {"你们", "𓍿𓈖𓏥", "ṯn", "𓈖𓏏𓍿𓈖𓏥", "ntṯn", {"您们"}, {"𓍿𓈖", "𓏏𓈖𓏥"}},
                           {"他们", "𓋴𓈖𓏥", "sn", "𓈖𓏏𓋴𓈖𓏥", "ntsn", {"她们", "它们"}, {"𓋴𓈖", "𓊃𓈖", "𓊃𓈖𓏥"}}};

const QString possessive = "名词 + 后缀代词。汉语的“的”表示所属。";
const QString genitive = "直接属格。被修饰的名词在前，所属者在后。";
const QString nominal = "独立代词 + 名词。这里不单独翻译“是”。";
const QString location = "用 jw 引出地点句，代词作主语时接在 jw 后。";
const QString naming = "疑问词 ptr 在前，rn 后接表示所属的代词。";
const QString has = "用 jw n 表示拥有，所属者接在介词 n 后。";
const QString ptr = "𓊪𓏏𓂋";
const QString jw = "𓇋𓅱";
const QString rn = "𓂋𓈖";

struct Spatial {
    QString tail, prep, reading;
};
const QList<Spatial> places{{"里", "𓅓", "m"}, {"上", "𓁷𓏤", "ḥr"}, {"下", "𓄡𓂋", "ẖr"}};

QString personNote(const Person &p) {
    if (p.ending == "k")
        return "此处采用阳性形式，阴性为 =ṯ（𓍿）。";
    if (p.ending == "ṯ")
        return "此处为阴性形式。";
    if (p.ending == "i")
        return "第一人称也可写作𓇋或𓁐。";
    return {};
}
} // namespace

void Engine::addPronouns() {
    for (const auto &p : people)
        add({p.independent, p.reading, p.zh, "independent", p.names, "独立人称代词。" + personNote(p), {}});
}

void Engine::form(const Phrase &p, const QStringList &zhVariants, const QStringList &egVariants) {
    auto addForm = [&](QHash<QString, Phrase> &table, const QString &key, bool reverse) {
        maxKey = std::max(maxKey, int(key.size()));
        auto it = table.find(key);
        if (it == table.end()) {
            table.insert(key, p);
            return;
        }
        auto alt = reverse ? p.zh : p.glyph;
        if (alt != (reverse ? it->zh : it->glyph) && !it->alternatives.contains(alt))
            it->alternatives += (it->alternatives.isEmpty() ? "" : " · ") + alt;
    };
    addForm(zhForms, p.zh, false);
    for (const auto &v : zhVariants)
        addForm(zhForms, v, false);
    auto reverse = [&](const QString &g) {
        // A lexicalized spelling such as sꜣt (daughter) outranks a possible
        // suffix analysis. Do not silently reinterpret whole dictionary words.
        auto ids = egIndex.value(g);
        if (!ids.isEmpty() && !entries.at(ids.front()).sign() && entries.at(ids.front()).category != "phrase")
            return;
        addForm(egForms, g, true);
    };
    reverse(p.glyph);
    for (const auto &v : egVariants)
        reverse(v);
}

void Engine::addGrammar() {
    // Limit agreement to singular heads of known gender. Absence of final t
    // alone does not determine gender.
    const QSet<QString> feminine{"母亲", "妻子",   "女儿", "姐妹",   "女神", "城市", "神殿", "眼睛",
                                 "道路", "地平线", "年",   "女主人", "王后", "大厅", "白冠", "战车"};
    const QSet<QString> masculine{"名字", "房子", "房屋", "人",   "父亲",   "儿子", "兄弟",   "丈夫",
                                  "国王", "主人", "神",   "孩子", "朋友",   "书吏", "祭司",   "医生",
                                  "男人", "猫",   "狗",   "心",   "太阳",   "宫殿", "方尖碑", "石碑",
                                  "墙",   "篮子", "风",   "花园", "金字塔", "王宫"};
    const QSet<QString> close{"父亲", "母亲", "爸爸", "妈妈", "父母", "哥哥", "弟弟", "兄弟",
                              "姐妹", "儿子", "女儿", "妻子", "丈夫", "老师", "家",   "朋友"};
    for (const auto &e : std::as_const(entries)) {
        if (!e.noun() || e.zh.contains("……") || e.reading.contains('/') || e.reading.contains(' '))
            continue;
        const QStringList heads = QStringList{e.zh} + e.aliases;
        for (const auto &p : people) {
            QStringList zhVariants, egVariants;
            for (const auto &person : QStringList{p.zh} + p.names)
                for (const auto &head : heads) {
                    zhVariants << person + "的" + head;
                    if (close.contains(head) || head == "姐姐" || head == "妹妹")
                        zhVariants << person + head;
                }
            for (const auto &suffix : p.variants)
                egVariants << e.glyph + suffix;
            form({p.zh + "的" + e.zh,
                  e.glyph + p.suffix,
                  e.reading + "=" + p.ending,
                  possessive + personNote(p),
                  {},
                  true},
                 zhVariants, egVariants);
        }
        bool fem = feminine.contains(e.zh);
        if (!fem && !masculine.contains(e.zh))
            continue;
        for (bool proximal : {true, false}) {
            QString det = proximal ? "这" : "那";
            QString suffix = QString(fem ? "𓏏" : "𓊪") + (proximal ? "𓈖" : "𓆑");
            QString reading = QString(fem ? "t" : "p") + (proximal ? "n" : "f");
            QString classifier = "个";
            if (e.reading == "pr")
                classifier = "座";
            else if (e.zh == "猫" || e.zh == "狗")
                classifier = "只";
            else if (e.zh == "国王" || e.zh == "老师" || e.zh == "医生")
                classifier = "位";
            QStringList vs;
            for (const auto &h : heads) {
                vs << det + h << det + "个" + h << det + classifier + h;
                if (e.reading == "pr")
                    vs << det + "所" + h << det + "间" + h << det + "栋" + h;
            }
            form({det + classifier + e.zh,
                  e.glyph + suffix,
                  e.reading + " " + reading,
                  "指示词放在名词后，与名词的性和数一致。",
                  {},
                  true},
                 vs);
        }
        struct Modifier {
            QString zh, glyph, reading;
            QStringList other;
        };
        const QList<Modifier> modifiers{
            {"美丽的", "𓄤𓆑𓂋", "nfr", {"美丽", "美好的", "好的", "漂亮的", "漂亮", "好", "美"}},
            {"大", "𓉻𓂝𓄿", "ꜥꜣ", {"大的", "巨大的", "伟大的"}},
            {"小", "𓈖𓂧𓋴", "nḏs", {"小的"}}};
        for (const auto &m : modifiers) {
            QStringList vs;
            for (const auto &h : heads)
                for (const auto &adj : QStringList{m.zh} + m.other)
                    vs << adj + h;
            auto g = m.glyph + (fem ? "𓏏" : "");
            auto r = m.reading + (fem ? "t" : "");
            form({m.zh + e.zh,
                  e.glyph + g,
                  e.reading + " " + r,
                  fem ? "形容词放在阴性单数名词后，加阴性词尾 t。" : "形容词放在阳性单数名词后。",
                  {},
                  true},
                 vs);
            // The possessive suffix belongs to the noun and comes before
            // an attributive adjective. Reuse the gender of the same head.
            for (const auto &p : people) {
                QStringList variants, spellings;
                for (const auto &v : vs)
                    variants << p.zh + "的" + v;
                for (const auto &suffix : p.variants)
                    spellings << e.glyph + suffix + g;
                form({p.zh + "的" + m.zh + e.zh,
                      e.glyph + p.suffix + g,
                      e.reading + "=" + p.ending + " " + r,
                      "后缀代词紧跟名词，形容词放在后面。" + personNote(p),
                      {},
                      true},
                     variants, spellings);
            }
        }
    }
}

std::optional<Phrase> Engine::noun(const QString &s, bool zh) const {
    const auto &forms = zh ? zhForms : egForms;
    if (auto f = forms.constFind(s); f != forms.cend())
        return f.value();
    const auto ids = (zh ? zhIndex : egIndex).value(s);
    for (int id : ids) {
        const auto &e = entries.at(id);
        if (e.noun())
            return Phrase{e.zh, e.glyph, e.reading, e.note, {}, false};
    }
    return {};
}

std::optional<Phrase> Engine::clause(const QString &s, bool zh) const {
    // Bound work for pasted passages. The segmenter still handles longer input.
    if (s.size() > 128)
        return {};
    const auto &forms = zh ? zhForms : egForms;
    if (auto f = forms.constFind(s); f != forms.cend())
        return f.value();
    for (const auto &p : people) {
        auto possess = p.zh + "的名字";
        const bool fullName = s.startsWith(possess + "是") || s.startsWith(possess + "叫");
        QString suffix = p.suffix;
        if (zh) {
            if (s == possess + "是什么" || s == possess + "叫什么" || s == p.zh + "叫什么名字" ||
                s == p.zh + "叫什么")
                return Phrase{p.zh + "叫什么名字", ptr + rn + suffix, "ptr rn=" + p.ending,
                              naming + personNote(p)};
            if (fullName || s.startsWith(p.zh + "叫")) {
                const auto name = s.mid(fullName ? possess.size() + 1 : p.zh.size() + 1);
                for (int id : zhIndex.value(name)) {
                    const auto &e = entries.at(id);
                    if (e.category == "deity" || e.category == "proper")
                        return Phrase{s, e.glyph + rn + suffix, e.reading + " rn=" + p.ending,
                                      "专名在前，后接表示所属的名字。"};
                }
            }
            if (s.startsWith(p.zh + "是")) {
                if (auto n = noun(s.mid(p.zh.size() + 1), true))
                    return Phrase{s, p.independent + n->glyph, p.reading + " " + n->reading, nominal};
            }
            if (s.startsWith(p.zh + "有")) {
                if (auto n = noun(s.mid(p.zh.size() + 1), true))
                    return Phrase{s, jw + "𓈖" + suffix + n->glyph, "jw n=" + p.ending + " " + n->reading,
                                  has};
            }
        } else {
            if (s.startsWith(p.independent)) {
                if (auto n = noun(s.mid(p.independent.size()), false))
                    return Phrase{p.zh + "是" + n->zh, s, p.reading + " " + n->reading, nominal};
            }
            for (const auto &ending : QStringList{suffix} + p.variants) {
                if (s.endsWith(rn + ending)) {
                    auto name = s.chopped(rn.size() + ending.size());
                    for (int id : egIndex.value(name)) {
                        const auto &e = entries.at(id);
                        if (e.category == "deity" || e.category == "proper")
                            return Phrase{possess + "是" + e.zh, s, e.reading + " rn=" + p.ending,
                                          "专名在前，后接表示所属的名字。"};
                    }
                }
                if (s == ptr + rn + ending)
                    return Phrase{p.zh + "叫什么名字", s, "ptr rn=" + p.ending, naming + personNote(p)};
                auto prefix = jw + "𓈖" + ending;
                if (s.startsWith(prefix)) {
                    if (auto n = noun(s.mid(prefix.size()), false))
                        return Phrase{p.zh + "有" + n->zh, s, "jw n=" + p.ending + " " + n->reading, has};
                }
            }
        }
    }

    // Small transitive frames. A pronominal subject is a suffix, whereas
    // a pronominal direct object uses the dependent series.
    struct Object {
        QString zh, glyph, reading;
    };
    const QList<Object> objects{{"我", "𓅱𓀀", "wi"},   {"你", "𓍿𓅱", "ṯw"},  {"他", "𓇓𓅱", "sw"},
                                {"她", "𓋴𓏭", "sy"},   {"我们", "𓈖𓏥", "n"}, {"你们", "𓍿𓈖𓏥", "ṯn"},
                                {"他们", "𓋴𓈖𓏥", "sn"}};
    const QString verbal = "动词在前，主语用后缀代词。代词宾语用从属形式。此处未区分时态和语气。";
    for (const auto &verb : std::as_const(entries)) {
        if (verb.category != "verb" ||
            !QStringList{"sḏm", "wnm", "mꜣꜣ", "mrj", "ḏd", "rḫ"}.contains(verb.reading))
            continue;
        for (const auto &p : people) {
            QString tail;
            if (zh) {
                if (!s.startsWith(p.zh))
                    continue;
                for (const auto &v : QStringList{verb.zh} + verb.aliases) {
                    if (s.startsWith(p.zh + v) && v.size() + p.zh.size() < s.size()) {
                        tail = s.mid(p.zh.size() + v.size());
                        break;
                    }
                }
            } else {
                if (!s.startsWith(verb.glyph + p.suffix))
                    continue;
                tail = s.mid(verb.glyph.size() + p.suffix.size());
            }
            if (tail.isEmpty())
                continue;
            auto assemble = [&](QString label, QString glyph, QString reading) {
                return Phrase{p.zh + verb.zh + label, verb.glyph + p.suffix + glyph,
                              verb.reading + "=" + p.ending + " " + reading, verbal};
            };
            for (const auto &o : objects)
                if (tail == (zh ? o.zh : o.glyph))
                    return assemble(o.zh, o.glyph, o.reading);
            if (auto obj = noun(tail, zh))
                return assemble(obj->zh, obj->glyph, obj->reading);
        }
    }

    auto spatial = [&](QString subject, QString rest) -> std::optional<Phrase> {
        QString who, start, read;
        for (const auto &p : people) {
            if (zh ? (subject == p.zh || p.names.contains(subject))
                   : (subject == p.suffix || p.variants.contains(subject))) {
                who = p.zh;
                start = jw + p.suffix;
                read = "jw=" + p.ending;
                break;
            }
        }
        if (who.isEmpty() && !subject.isEmpty()) {
            auto n = noun(subject, zh);
            if (!n)
                return {};
            who = n->zh;
            start = jw + n->glyph;
            read = "jw " + n->reading;
        }
        for (const auto &place : places) {
            QString head;
            if (zh) {
                head = rest;
                if (head.endsWith(place.tail + "面"))
                    head.chop(2);
                else if (head.endsWith(place.tail))
                    head.chop(1);
                else if (place.reading != "m")
                    continue;
            } else {
                if (!rest.startsWith(place.prep))
                    continue;
                head = rest.mid(place.prep.size());
            }
            if (auto n = noun(head, zh)) {
                auto tail = place.tail;
                if (subject.isEmpty())
                    return Phrase{"在" + n->zh + tail, place.prep + n->glyph,
                                  place.reading + " " + n->reading, "用介词表示方位，名词放在介词后。"};
                return Phrase{who + "在" + n->zh + tail, start + place.prep + n->glyph,
                              read + " " + place.reading + " " + n->reading, location};
            }
        }
        return {};
    };
    if (zh) {
        auto at = s.indexOf("在");
        if (at >= 0)
            if (auto loc = spatial(s.left(at), s.mid(at + 1)))
                return loc;
    } else if (s.startsWith(jw)) {
        for (int i = int(jw.size()) + 2; i < s.size(); i += 2)
            if (auto loc = spatial(s.mid(jw.size(), i - jw.size()), s.mid(i)))
                return loc;
    }

    if (!zh && !egIndex.contains(s))
        if (auto loc = spatial({}, s))
            return loc;

    // Only propose direct genitives for a whole two-noun unit. A known
    // spelling overrides that guess. Chinese explicitly marks it with 的.
    const auto &idx = zh ? zhIndex : egIndex;
    if (idx.contains(s))
        return {};
    for (int split = zh ? 1 : 2; split < s.size(); split += zh ? 1 : 2) {
        if (zh && s.at(split) != QChar(0x7684))
            continue;
        auto left = noun(s.left(split), zh);
        if (!left)
            continue;
        auto right = noun(s.mid(split + (zh ? 1 : 0)), zh);
        if (!right)
            continue;
        const auto &a = zh ? *right : *left;
        const auto &b = zh ? *left : *right;
        if (a.grammar || a.reading.contains(' ') || a.reading.contains('/'))
            continue;
        return Phrase{b.zh + "的" + a.zh,
                      a.glyph + b.glyph,
                      a.reading + " " + b.reading,
                      genitive,
                      zh ? QString() : a.zh + " · " + b.zh,
                      true};
    }
    return {};
}
