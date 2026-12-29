#include "Engine.h"
#include <QClipboard>
#include <QFile>
#include <QGuiApplication>
#include <QRegularExpression>
#include <algorithm>

namespace {
template <class F> void rows(const QString &path, int size, F read) {
    QFile f(":/" + path);
    if (!f.open(QIODevice::ReadOnly))
        qFatal("Missing resource %s", qPrintable(path));
    while (!f.atEnd()) {
        auto line = QString::fromUtf8(f.readLine());
        if (line.startsWith('#') || line.startsWith("glyph\t") || line.trimmed().isEmpty())
            continue;
        while (line.endsWith('\n') || line.endsWith('\r'))
            line.chop(1);
        auto fields = line.split('\t');
        if (fields.size() < size)
            qFatal("Invalid row in %s", qPrintable(path));
        read(fields);
    }
}

QString normalizeCode(QString code) {
    static const QRegularExpression zero("^([A-Z]+)0+(?=[0-9])");
    return code.toUpper().replace(zero, "\\1");
}

QString stripLayout(const QString &s) {
    QString text;
    for (auto c : s.toUcs4()) {
        if ((c >= 0x13430 && c <= 0x13438) || (c >= 0x1343c && c <= 0x1343f) || c == 0xfe0f || c == 0xfe0e ||
            c == 0x200b)
            continue;
        text += QChar::fromUcs4(c);
    }
    return text;
}

bool isGlyph(char32_t cp) { return cp >= 0x13000 && cp <= 0x143ff; }
} // namespace

void Engine::add(Entry e) {
    int id = count();
    auto insert = [&](Index &index, const QString &key) {
        if (key.isEmpty() || key.contains("……"))
            return;
        auto &ids = index[key];
        if (!ids.contains(id))
            ids.append(id);
        maxKey = std::max(maxKey, int(key.size()));
    };
    if (!e.sign()) {
        insert(zhIndex, e.zh);
        for (auto &alias : e.aliases)
            insert(zhIndex, alias);
    }
    insert(egIndex, e.glyph);
    entries.append(std::move(e));
}

Engine::Engine() {
    for (const auto *name : {"assets/TSCharacters.txt", "assets/TSPhrases.txt"}) {
        rows(name, 2, [&](const QStringList &f) {
            conversions.insert(f[0], f[1].section(' ', 0, 0));
            maxConversion = std::max(maxConversion, int(f[0].size()));
        });
    }
    addPronouns();
    QHash<QString, int> seen;
    for (const auto *file : {"data/supplement.tsv", "data/lexicon.tsv"}) {
        rows(file, 6, [&](const QStringList &f) {
            Entry e{f[0],
                    f[1],
                    simplified(f[2]),
                    f[3],
                    simplified(f[4]).split('|', Qt::SkipEmptyParts),
                    simplified(f[5]),
                    {}};
            auto key = e.glyph + "\t" + e.zh + "\t" + e.category.section('/', 0, 0);
            if (seen.contains(key)) {
                int id = seen.value(key);
                for (auto &alias : e.aliases) {
                    if (entries[id].aliases.contains(alias) || alias == e.zh)
                        continue;
                    entries[id].aliases << alias;
                    zhIndex[alias] << id;
                    maxKey = std::max(maxKey, int(alias.size()));
                }
                return;
            }
            seen.insert(key, count());
            add(e);
        });
    }
    rows("data/signs.tsv", 3,
         [&](const QStringList &f) { add({f[0], {}, f[2], "catalog", {}, "字形分类，仅用于检索。", f[1]}); });
    addGrammar();
}

QString Engine::simplified(const QString &s) const {
    QString result;
    for (int i = 0; i < s.size();) {
        int n = std::min(maxConversion, int(s.size()) - i);
        for (; n > 0; --n) {
            auto it = conversions.constFind(s.mid(i, n));
            if (it != conversions.cend()) {
                result += it.value();
                i += n;
                break;
            }
        }
        if (!n)
            result += s[i++];
    }
    return result;
}

QVariantList Engine::search(QString query, int limit) const {
    auto q = simplified(stripLayout(query.trimmed())).normalized(QString::NormalizationForm_C).toLower();
    QVariantList results;
    if (q.size() > 256 || limit < 1)
        return results;
    if (!q.isEmpty()) {
        auto cp = q.toUcs4();
        bool zh = !std::any_of(cp.cbegin(), cp.cend(), isGlyph);
        if (auto phrase = clause(q, zh)) {
            results.append(QVariantMap{{"glyph", phrase->glyph},
                                       {"reading", phrase->reading},
                                       {"zh", phrase->zh},
                                       {"code", QString()},
                                       {"note", phrase->note},
                                       {"category", "grammar"}});
            if (limit == 1)
                return results;
        }
    }
    QList<QPair<int, int>> ranked;
    auto code = normalizeCode(q);
    for (int i = 0; i < count(); ++i) {
        const auto &e = entries.at(i);
        int score = 0;
        if (!q.isEmpty()) {
            if (e.sign() &&
                (normalizeCode(e.code) == code || q == "u+" + QString::number(e.glyph.toUcs4().front(), 16)))
                score = 0;
            else if (e.zh == q || e.glyph == q || e.reading.compare(q, Qt::CaseInsensitive) == 0)
                score = 1;
            else if (e.aliases.contains(q))
                score = 2;
            else if (e.zh.startsWith(q) || e.glyph.startsWith(q) ||
                     e.reading.startsWith(q, Qt::CaseInsensitive) ||
                     (e.sign() &&
                      (e.code.startsWith(q, Qt::CaseInsensitive) || normalizeCode(e.code).startsWith(code))))
                score = 3;
            else if (e.zh.contains(q) || e.glyph.contains(q) || e.reading.contains(q, Qt::CaseInsensitive) ||
                     e.aliases.join('|').contains(q))
                score = 4;
            else if (e.note.contains(q) || e.category.contains(q))
                score = 5;
            else
                continue;
        }
        ranked.append({score, i});
    }
    std::sort(ranked.begin(), ranked.end());
    for (auto p : ranked) {
        const auto &e = entries.at(p.second);
        QString note = e.note;
        if (!e.aliases.isEmpty())
            note += "  " + e.aliases.join("、");
        results.append(QVariantMap{{"glyph", e.glyph},
                                   {"reading", e.reading},
                                   {"zh", e.zh},
                                   {"code", e.code},
                                   {"note", note},
                                   {"category", e.category}});
        if (results.size() >= limit)
            break;
    }
    return results;
}

QVariantMap Engine::translate(QString text, QString mode) const {
    text = stripLayout(text.normalized(QString::NormalizationForm_C));
    const auto codes = text.toUcs4();
    const bool zh = mode == "zh" || (mode != "egy" && !std::any_of(codes.cbegin(), codes.cend(), isGlyph));
    const auto &index = zh ? zhIndex : egIndex;
    const auto &forms = zh ? zhForms : egForms;
    QVariantList tokens;
    QString output;
    QStringList readings;
    int unknown = 0;
    auto emitPart = [&](const QString &source, const QString &target, const QString &reading,
                        const QString &note, const QString &alternatives, const QString &kind) {
        output += target;
        if (!reading.isEmpty())
            readings << reading;
        if (kind == "unknown")
            ++unknown;
        tokens.append(QVariantMap{{"source", source},
                                  {"target", target},
                                  {"reading", reading},
                                  {"note", note},
                                  {"alternatives", alternatives},
                                  {"kind", kind}});
    };
    auto render = [&](const QString &source, const Phrase &p) {
        emitPart(source, zh ? p.glyph : p.zh, p.reading, p.note, p.alternatives, "grammar");
    };
    auto process = [&](const QString &s) {
        if (s.isEmpty())
            return;
        if (auto parsed = clause(s, zh)) {
            render(s, *parsed);
            return;
        }
        if (zh) {
            // Keep an unattested personal name together rather than translating
            // its characters as unrelated dictionary words.
            static const QRegularExpression name("^(我|你|他|她)(的名字是|的名字叫|叫)(.*)$");
            const auto m = name.match(s);
            if (m.hasMatch() && !m.captured(3).startsWith("什么")) {
                const auto subject = m.captured(1) + "的名字";
                auto p = zhForms.value(subject);
                auto who = m.captured(3);
                if (who.isEmpty())
                    emitPart("…", "⟦…⟧", {}, "这里需要填写名字。", {}, "unknown");
                else
                    emitPart(who, "⟦" + who + "⟧", {}, "词典中没有这个专名的可靠写法。", {}, "unknown");
                render(m.captured(1) + m.captured(2), p);
                return;
            }
        }
        // Minimize unknown symbols first, then segment count. One fallback step
        // consumes a complete Unicode scalar, never half of a hieroglyph.
        struct Path {
            int cost = 0, len = 0;
            bool missing = false;
        };
        int n = int(s.size());
        QList<Path> best(n + 1);
        for (int i = n - 1; i >= 0; --i) {
            if (s.at(i).isLowSurrogate())
                continue;
            int width = s.at(i).isHighSurrogate() && i + 1 < n ? 2 : 1;
            Path chosen{best.at(i + width).cost + 4 * (n + 1), width, true};
            for (int len = std::min(n - i, maxKey); len >= width; --len) {
                if (s.at(i + len - 1).isHighSurrogate())
                    continue;
                auto key = s.mid(i, len);
                auto ids = index.constFind(key);
                bool grammar = forms.contains(key);
                if (!grammar && ids == index.cend())
                    continue;
                int penalty = grammar ? 2 : (entries.at(ids.value().first()).sign() ? 4 : 3);
                int cost = best.at(i + len).cost + penalty;
                if (cost < chosen.cost)
                    chosen = {cost, len, false};
            }
            best[i] = chosen;
        }
        for (int i = 0; i < n;) {
            auto step = best.at(i);
            auto key = s.mid(i, step.len);
            i += step.len;
            if (step.missing) {
                emitPart(key, "⟦" + key + "⟧", {}, "未收录或缺少上下文。", {}, "unknown");
                continue;
            }
            if (auto it = forms.constFind(key); it != forms.cend()) {
                render(key, it.value());
                continue;
            }
            auto ids = index.value(key);
            // Prefer a headword to an alias, keeping all distinct readings visible.
            if (zh)
                std::stable_partition(ids.begin(), ids.end(), [&](int j) { return entries.at(j).zh == key; });
            const Entry &first = entries.at(ids.front());
            if (first.sign()) {
                emitPart(key, "〔" + first.code + "〕", {}, first.note, {}, "sign");
                continue;
            }
            auto target = zh ? first.glyph : first.zh;
            QStringList alternatives;
            for (auto id : ids) {
                const auto &other = entries.at(id);
                const auto &value = zh ? other.glyph : other.zh;
                if (!other.sign() && target != value && !alternatives.contains(value))
                    alternatives << value;
            }
            emitPart(key, target, first.reading, first.note, alternatives.join(" · "),
                     alternatives.isEmpty() ? "word" : "ambiguous");
        }
    };
    QString chunk;
    for (char32_t c : (zh ? simplified(text) : text).toUcs4()) {
        if (c == '\r')
            continue;
        if (c == '\n' || QChar::isPunct(c)) {
            process(chunk);
            chunk.clear();
            QString sep = QString::fromUcs4(&c, 1);
            emitPart(sep, sep, {}, {}, {}, "punctuation");
        } else if (!QChar::isSpace(c))
            chunk += QChar::fromUcs4(c);
    }
    process(chunk);
    return {{"output", output},
            {"direction", zh ? "zh" : "egy"},
            {"tokens", tokens},
            {"unknown", unknown},
            {"transliteration", readings.join(' ')}};
}

void Engine::copy(QString text) const { QGuiApplication::clipboard()->setText(text); }
QString Engine::paste() const { return QGuiApplication::clipboard()->text(); }
