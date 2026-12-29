# Reading a result · 译文说明

The translator is a reference tool for short Middle Egyptian expressions. It uses linear Unicode spellings. The script often permits different readings of one sequence. The first suggestion is a candidate. The notes show alternatives, including alternative sign sequences for a Chinese word.

本工具以中古埃及语的短语和简单句为主。词典中的符号按线性顺序排列。同一组符号可能有不同的读法，首选结果需要结合原文核对。没有把握的专名会保留在 ⟦ ⟧ 中。

## Examples and scope

| Input | Analysis | Rule |
| --- | --- | --- |
| 我的名字 | rn=i | rn means name. The first-person suffix =i follows it. Chinese 的 links the two and has no separate sign here. |
| 他的房子 | pr=f | pr means house. The suffix =f marks a masculine third-person possessor. |
| 父亲的名字 | rn jt | In a direct genitive, the possessed noun precedes the possessor. The reverse reading is a hypothesis if two adjacent nouns can stand independently. |
| 这个名字 | rn pn | A singular demonstrative follows a noun of known gender. |
| 美丽的女儿 | sꜣt nfrt | The adjective follows the feminine singular noun and takes the feminine ending. |
| 我的好朋友 | smr=i nfr | The possessive suffix is attached to the head before its adjective. |
| 在房子里 | m pr | Both parts of the Chinese location marker are handled by a single preposition. |
| 我的名字叫阿蒙 | jmn rn=i | A known proper name precedes the expression for my name. The name is preserved in brackets if its spelling is unknown. |
| 我是你的父亲 | ink jt=k | The subject is an independent pronoun. The second-person suffix belongs to father. |
| 你叫什么名字？ | ptr rn=k | The question word precedes the noun and suffix. |
| 我在房子里 | jw=i m pr | A supporting particle carries the subject. The preposition introduces the location. |
| 她有房子 | jw n=s pr | The preposition n carries the possessor. |
| 他吃面包 | wnm=f t | A verb with a suffix subject precedes a noun object. |

The equals sign joins a suffix to its host in transliteration. Some older entries use dots or hyphens. The default second person singular uses masculine =k. Feminine =ṯ is also recognized. The default first-person sign is 𓀀. Written variants include 𓁐 and 𓇋. Different sign choices reflect context. The translator does not infer a person's gender.

## How matches are chosen

1. The input is normalized to NFC and common Egyptian layout controls are removed for matching. Chinese lookup uses a longest-match pass over two OpenCC tables. Regional idioms and all traditional variants are outside this conversion.
2. Complete grammatical matches take priority, including some omitted 的 forms for close relationships. Pronoun possession, direct genitives, selected adjectives, demonstratives, name questions, nominal sentences, possession and location clauses have separate rules. A small transitive pattern accepts a pronominal subject and a noun or dependent pronoun object for hearing, eating, seeing, loving, saying and knowing. It does not infer tense, mood or aspect.
3. Otherwise dynamic programming searches for a segmentation with few unknown symbols and a preference for longer units. The supplement has priority over legacy entries for identical headwords. Catalogue groups never turn into translations. An unglossed sign appears by number in 〔 〕. Unknown input appears in ⟦ ⟧.
4. A dictionary match alone cannot establish the intended syntax. The engine does not reconstruct missing signs, analyze every verb form, resolve all homographs, recover quadrat layout or translate arbitrary inscriptions. Modern greetings and many inherited spellings are approximate. Check original texts and dates.

## Sources

- A. H. Gardiner, *Egyptian Grammar*, 3rd ed., Griffith Institute, Oxford, 1957. See §§ 34–35 for suffix pronouns, §§ 64–65 for independent pronouns, §§ 85–86 for genitives, §§ 114–117 for adverbial predicates, §§ 125–127 for nominal predication, plus the sign list and vocabulary.
- Bibliotheca Alexandrina, *Learn Hieroglyphs*. [Suffixes](https://www.bibalex.org/learnhieroglyphs/lesson/LessonDetails_En.aspx?l=83), [dependent pronouns](https://www.bibalex.org/learnhieroglyphs/lesson/LessonDetails_En.aspx?l=84), [independent forms](https://www.bibalex.org/learnhieroglyphs/lesson/LessonDetails_En.aspx?l=85), [attributes](https://www.bibalex.org/learnhieroglyphs/lesson/LessonDetails_En.aspx?l=74), [demonstratives](https://www.bibalex.org/learnhieroglyphs/lesson/LessonDetails_En.aspx?l=82), [nominal clauses](https://www.bibalex.org/learnhieroglyphs/lesson/LessonDetails_En.aspx?l=140) and [verbal clauses](https://www.bibalex.org/learnhieroglyphs/lesson/LessonDetails_En.aspx?l=138).
- Charles N. Li and Sandra A. Thompson, *Mandarin Chinese: A Functional Reference Grammar*, University of California Press, 1981. Noun phrases and attributive modification.
- [Word-by-word references to the Thesaurus Linguae Aegyptiae and sign lists](../data/sources.md), [Unicode Egyptian Hieroglyphs](https://www.unicode.org/charts/PDF/U13000.pdf).
