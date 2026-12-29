# 词典与符号表

| 文件 | 数据行数 | 用途 |
| --- | ---: | --- |
| [lexicon.tsv](lexicon.tsv) | 627 | 项目原有词典，包含词形、转写、简体中文释义和检索别名。 |
| [supplement.tsv](supplement.tsv) | 98 | 补充常用词和其他写法。下表列出各条目的参考依据。 |
| [signs.tsv](signs.tsv) | 1,072 | 按符号编号或 Unicode 码位查找字形及所属类别。类别名称并非译义。 |

行数不含表头。加载时，程序先读取补充词条，再读取原有词典。若字形、中文释义和主要词类都相同，程序会合并检索别名，保留先读入的条目。词典中的不同义项会分开显示。

例如，查询 `A1` 可查到字形 **𓀀**。在 **𓂋𓈖𓀀**（`rn=i`，我的名字）中，末尾的 **𓀀** 表示第一人称单数。这个用法由[语法规则](../docs/grammar.md)说明。

## 补充词条的依据

本表对应 [supplement.tsv](supplement.tsv)。中文释义、检索别名和提示由本项目编写。别名方便查找，部分只适合特定语境。两种写法可能对应同一个词，同一种写法也可能有多个义项。

- 数字链接指向 [Thesaurus Linguae Aegyptiae](https://thesaurus-linguae-aegyptiae.de/) 的词条编号，供核对词形、词义、时代和书目。编纂单位为柏林－勃兰登堡科学院和莱比锡萨克森科学院。各词条页面列出具体编者与贡献者。
- 字母加数字是 [加德纳符号表](https://www.egyptianhieroglyphs.net/gardiners-sign-list/) 的符号编号。字符与编号按 [Unicode 码表](https://www.unicode.org/Public/18.0.0/charts/nameslist/13000/) 核对，以免图表中的字形错位。单符号条目只列出一种可用的表意读法。它们也可能是表音符或限定符，不能逐字套译。另见伦敦大学学院的[表意符示例](https://www.ucl.ac.uk/museums-static/digitalegypt/writing/ideogramms.html)。
- 转写沿用项目中的简写习惯，例如省略词尾前的点，用 sꜣ 对应 zꜣ，用 mrj 对应 mri̯。符号按线性顺序书写，不保留原碑的分组与朝向。词条跨越不同历史时期，单个词条的收录不能证明整句话在某一时期有文献例证。

| 词形 | 转写 | 中文 | 依据 |
| --- | --- | --- | --- |
| 𓂋𓈖 | rn | 名字 | [94700](https://thesaurus-linguae-aegyptiae.de/lemma/94700) |
| 𓉐 | pr | 房子 | [60220](https://thesaurus-linguae-aegyptiae.de/lemma/60220)、O1 |
| 𓉐𓏤 | pr | 房屋 | [60220](https://thesaurus-linguae-aegyptiae.de/lemma/60220) |
| 𓈗 | mw | 水 | [69000](https://thesaurus-linguae-aegyptiae.de/lemma/69000) |
| 𓇋𓏏 | jt | 父亲 | [32820](https://thesaurus-linguae-aegyptiae.de/lemma/32820) |
| 𓅐𓏏 | mwt | 母亲 | [69040](https://thesaurus-linguae-aegyptiae.de/lemma/69040) |
| 𓌢𓀀 | sn | 兄弟 | [136230](https://thesaurus-linguae-aegyptiae.de/lemma/136230) |
| 𓌢𓈖𓏏𓁐 | snt | 姐妹 | [136260](https://thesaurus-linguae-aegyptiae.de/lemma/136260) |
| 𓅭𓏤 | sꜣ | 儿子 | [125510](https://thesaurus-linguae-aegyptiae.de/lemma/125510) |
| 𓅭𓏏 | sꜣt | 女儿 | [125630](https://thesaurus-linguae-aegyptiae.de/lemma/125630) |
| 𓈟𓏏𓁐 | ḥmt | 妻子 | [104730](https://thesaurus-linguae-aegyptiae.de/lemma/104730) |
| 𓉔𓄿𓇋𓇋𓂺𓀀 | hꜣy | 丈夫 | [97390](https://thesaurus-linguae-aegyptiae.de/lemma/97390) |
| 𓂋𓍿𓀀 | rmṯ | 人 | [94530](https://thesaurus-linguae-aegyptiae.de/lemma/94530) |
| 𓁹𓏏𓏤 | jrt | 眼睛 | [28250](https://thesaurus-linguae-aegyptiae.de/lemma/28250) |
| 𓊹𓉗𓏏𓉐 | ḥwt-nṯr | 神殿 | [99940](https://thesaurus-linguae-aegyptiae.de/lemma/99940) |
| 𓊹 | nṯr | 神 | [90260](https://thesaurus-linguae-aegyptiae.de/lemma/90260) |
| 𓊹𓍛 | ḥm-nṯr | 祭司 | [104940](https://thesaurus-linguae-aegyptiae.de/lemma/104940) |
| 𓇓𓏏𓈖 | nswt | 国王 | [88040](https://thesaurus-linguae-aegyptiae.de/lemma/88040) |
| 𓎟 | nb | 主人 | [81650](https://thesaurus-linguae-aegyptiae.de/lemma/81650) |
| 𓉐𓉻 | pr-ꜥꜣ | 王宫 | [60430](https://thesaurus-linguae-aegyptiae.de/lemma/60430) |
| 𓊵 | ḥtp | 供桌 | [111210](https://thesaurus-linguae-aegyptiae.de/lemma/111210) |
| 𓊵 | ḥtp | 食物供品 | [111220](https://thesaurus-linguae-aegyptiae.de/lemma/111220) |
| 𓊵𓏥 | ḥtpw | 安宁 | [111260](https://thesaurus-linguae-aegyptiae.de/lemma/111260) |
| 𓋹𓈖𓐍 | ꜥnḫ | 生命 | [38540](https://thesaurus-linguae-aegyptiae.de/lemma/38540) |
| 𓂋𓂝𓇳 | rꜥw | 太阳 | [93290](https://thesaurus-linguae-aegyptiae.de/lemma/93290) |
| 𓆳𓏏𓏤 | rnpt | 年 | [94920](https://thesaurus-linguae-aegyptiae.de/lemma/94920) |
| 𓆓𓏏𓇿 | ḏt | 永恒 | [181400](https://thesaurus-linguae-aegyptiae.de/lemma/181400) |
| 𓅘𓎛𓇳𓎛 | nḥḥ | 永远 | [86570](https://thesaurus-linguae-aegyptiae.de/lemma/86570) |
| 𓅜𓐍𓏏𓈀 | ꜣḫt | 地平线 | [227](https://thesaurus-linguae-aegyptiae.de/lemma/227) |
| 𓄔𓅓 | sḏm | 听见 | [150560](https://thesaurus-linguae-aegyptiae.de/lemma/150560) |
| 𓆓𓂧 | ḏd | 说 | [185810](https://thesaurus-linguae-aegyptiae.de/lemma/185810) |
| 𓌸𓂋𓀁 | mrj | 爱 | [72470](https://thesaurus-linguae-aegyptiae.de/lemma/72470) |
| 𓌳𓁹𓄿𓄿 | mꜣꜣ | 看见 | [66270](https://thesaurus-linguae-aegyptiae.de/lemma/66270) |
| 𓁹 | jrj | 做 | [28550](https://thesaurus-linguae-aegyptiae.de/lemma/28550) |
| 𓂋𓏙 | rdj | 给 | [96700](https://thesaurus-linguae-aegyptiae.de/lemma/96700) |
| 𓈝𓅓𓂻 | šm | 去 | [154340](https://thesaurus-linguae-aegyptiae.de/lemma/154340) |
| 𓉐𓂋𓂻 | prj | 出去 | [60920](https://thesaurus-linguae-aegyptiae.de/lemma/60920) |
| 𓂻𓅱 | jwj | 来 | [21930](https://thesaurus-linguae-aegyptiae.de/lemma/21930) |
| 𓋹𓈖𓐍 | ꜥnḫ | 活着 | [38530](https://thesaurus-linguae-aegyptiae.de/lemma/38530) |
| 𓂋𓐍𓏛 | rḫ | 知道 | [95620](https://thesaurus-linguae-aegyptiae.de/lemma/95620) |
| 𓃹𓈖𓅓𓀁 | wnm | 吃 | [46710](https://thesaurus-linguae-aegyptiae.de/lemma/46710) |
| 𓆣𓂋 | ḫpr | 成为 | [116230](https://thesaurus-linguae-aegyptiae.de/lemma/116230) |
| 𓊵𓏏𓊪 | ḥtp | 感到满足 | [111230](https://thesaurus-linguae-aegyptiae.de/lemma/111230) |
| 𓄤𓆑𓂋 | nfr | 好 | [550034](https://thesaurus-linguae-aegyptiae.de/lemma/550034) |
| 𓉻𓂝𓄿𓏛 | ꜥꜣ | 大 | [450158](https://thesaurus-linguae-aegyptiae.de/lemma/450158) |
| 𓅓 | m | 在 | [400007](https://thesaurus-linguae-aegyptiae.de/lemma/400007) |
| 𓂋 | r | 向 | [91901](https://thesaurus-linguae-aegyptiae.de/lemma/91901) |
| 𓈖 | n | 为 | [400055](https://thesaurus-linguae-aegyptiae.de/lemma/400055) |
| 𓈖 | n | 的 | [78900](https://thesaurus-linguae-aegyptiae.de/lemma/78900) |
| 𓁷𓏤 | ḥr | 在上面 | [400090](https://thesaurus-linguae-aegyptiae.de/lemma/400090) |
| 𓎛𓈖𓂝 | ḥnꜥ | 与 | [106200](https://thesaurus-linguae-aegyptiae.de/lemma/106200)、[550300](https://thesaurus-linguae-aegyptiae.de/lemma/550300) |
| 𓋹𓍑𓋴 | ꜥnḫ-wḏꜣ-snb | 愿他长寿繁荣健康 | [400004](https://thesaurus-linguae-aegyptiae.de/lemma/400004) |
| 𓊹𓉻 | nṯr-ꜥꜣ | 大神 | [90360](https://thesaurus-linguae-aegyptiae.de/lemma/90360) |
| 𓅭𓇳 | sꜣ-Rꜥw | 拉神之子 | [126020](https://thesaurus-linguae-aegyptiae.de/lemma/126020) |
| 𓎟𓇾𓇾 | nb-tꜣwj | 两地之主 | [400038](https://thesaurus-linguae-aegyptiae.de/lemma/400038) |
| 𓂋𓂝𓇳𓎟 | rꜥw-nb | 每天 | [93320](https://thesaurus-linguae-aegyptiae.de/lemma/93320) |
| 𓂚 | ꜥḥꜣ | 战斗 | D34 |
| 𓂜 | n | 不 | D35 |
| 𓃂 | wꜥb | 洁净 | D60 |
| 𓄍 | wpt-rnpt | 新年 | F14 |
| 𓄔 | sḏm | 听 | F21 |
| 𓄣 | jb | 心 | F34 |
| 𓅉 | Ḥr-nbw | 金荷鲁斯 | G8 |
| 𓅒 | nbtj | 两位女神 | G16 |
| 𓆤 | bjtj | 下埃及之王 | L2 |
| 𓆵 | tr | 季节 | M6 |
| 𓆷 | ꜣḫt | 泛滥季 | M8 |
| 𓇠 | jt | 大麦 | M33 |
| 𓇭 | jrp | 葡萄酒 | M43 |
| 𓇰 | grḥ | 夜晚 | N2 |
| 𓇹 | ꜣbd | 月份 | N11 |
| 𓇽 | dwꜣt | 冥界 | N15 |
| 𓈀 | jw | 岛屿 | N18 |
| 𓈌 | ꜣḫt | 地平线 | N27 |
| 𓈐 | wꜣt | 道路 | N31 |
| 𓉒 | pr-ḥḏ | 国库 | O2 |
| 𓉓 | prt-ḫrw | 诵祭供品 | O3 |
| 𓉟 | ḥwt-ꜥꜣ | 大神殿 | O8 |
| 𓉡 | Ḥwt-Ḥr | 哈托尔 | O10 |
| 𓉦 | ꜥḥ | 宫殿 | O12 |
| 𓉩 | wsḫt | 大厅 | O15 |
| 𓉳 | ḥꜣb-sd | 塞德节 | O23 |
| 𓉶 | tḫn | 方尖碑 | O25 |
| 𓉸 | wḏ | 石碑 | O26 |
| 𓊅 | jnb | 墙 | O36 |
| 𓊚 | šnwt | 粮仓 | O51 |
| 𓊡 | ṯꜣw | 风 | P5 |
| 𓊸 | sntr | 熏香 | R7 |
| 𓊻 | ẖrt-nṯr | 墓地 | R10 |
| 𓊿 | jmnt | 西方 | R13 |
| 𓋁 | jꜣbt | 东方 | R15 |
| 𓋑 | ḥḏt | 白冠 | S1 |
| 𓋖 | sḫmtj | 双冠 | S5 |
| 𓋠 | ḥḏ | 白银 | S14 |
| 𓋡 | ḏꜥm | 金银合金 | S14a |
| 𓋺 | šwt | 影子 | S35 |
| 𓋽 | ḫw | 扇子 | S37 |
| 𓌝 | wrrt | 战车 | T17 |
