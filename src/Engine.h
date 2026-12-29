#pragma once
#include <QHash>
#include <QObject>
#include <QVariantMap>
#include <optional>

struct Entry {
    QString glyph, reading, zh, category;
    QStringList aliases;
    QString note, code;
    bool noun() const { return category.startsWith("noun") || category == "deity" || category == "place"; }
    bool sign() const { return category == "catalog"; }
};

struct Phrase {
    QString zh, glyph, reading, note, alternatives;
    bool grammar = false;
};

class Engine final : public QObject {
    Q_OBJECT
    Q_PROPERTY(int count READ count CONSTANT)
  public:
    Engine();
    int count() const { return int(entries.size()); }
    Q_INVOKABLE QVariantMap translate(QString text, QString mode) const;
    Q_INVOKABLE QVariantList search(QString query, int limit) const;
    Q_INVOKABLE void copy(QString text) const;
    Q_INVOKABLE QString paste() const;
    QString simplified(const QString &s) const;
    const QList<Entry> &dictionary() const { return entries; }

  private:
    using Index = QHash<QString, QList<int>>;
    QList<Entry> entries;
    Index zhIndex, egIndex;
    QHash<QString, QString> conversions;
    int maxConversion = 1, maxKey = 1;
    void add(Entry e);
    void addPronouns();
    void addGrammar();
    QHash<QString, Phrase> zhForms, egForms;
    void form(const Phrase &p, const QStringList &zhVariants = {}, const QStringList &egVariants = {});
    std::optional<Phrase> noun(const QString &s, bool zh) const;
    std::optional<Phrase> clause(const QString &s, bool zh) const;
};
