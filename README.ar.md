# لعبة إكس-أو (Tic-Tac-Toe) — مشروع C++ بالبرمجة الكائنية

لعبة تيك تاك تو بالكونسول، مكتوبة بلغة C++17 كمشروع لمادة البرمجة الكائنية.
اللعبة فيها وضعين (لاعب ضد لاعب، ولاعب ضد الكمبيوتر)، وتلات مستويات صعوبة للكمبيوتر مبنية بنمط
الاستراتيجية (Strategy Pattern)، واختيار الرمز X أو O، واختيار مين يبدأ، وعدّاد نقاط بيفضل محفوظ بين الجولات.

## المميزات

- **وضعين للعب:** لاعب ضد لاعب، ولاعب ضد الكمبيوتر.
- **تلات مستويات صعوبة** للكمبيوتر، وينفع يتغيروا وقت التشغيل:
  - **سهل:** حركة عشوائية (`RandomStrategy`).
  - **متوسط:** بيكسب لو عنده فرصة، ولو مفيش بيقفل على الخصم، وبعدها بياخد المنتصف، وبعدها ركن، وبعدها حركة عشوائية (`MediumStrategy`).
  - **صعب:** بحث Minimax، ومستحيل يتغلب (`MinimaxStrategy`).
- **اختيار الرمز:** اللاعب بيختار X أو O.
- **مين يبدأ:** بيتحدد قبل أول جولة، وبيتسأل تاني في كل جولة جديدة.
- **عدّاد نقاط:** فوز اللاعب الأول، فوز اللاعب التاني أو الكمبيوتر، والتعادل، مع **جولة جديدة** (النقاط بتفضل) و**تصفير النقاط**.
- **التحقق من الإدخال:** الأرقام الغلط أو الخانات المأخوذة بتترفض واللعبة بتسأل تاني.
- **كشف الفوز والتعادل** في كل الصفوف والأعمدة والقطرين.

## مفاهيم البرمجة الكائنية في المشروع

| المفهوم | مكانه في الكود |
|---|---|
| الوراثة | `HumanPlayer` و`ComputerPlayer` بيورثوا من الكلاس المجرد `Player`. |
| تعدد الأشكال | `Game` بيمسك `std::unique_ptr<Player>` وبينادي `getMove()` من غير ما يعرف النوع الحقيقي. |
| التغليف | `Board` بيخلي `cells[3][3]` خاصة، والبورد بيتغير بس من خلال `makeMove()` اللي بيتحقق من المكان والرمز. |
| نمط الاستراتيجية | `Strategy` واجهة، و`RandomStrategy` و`MediumStrategy` و`MinimaxStrategy` تطبيقات قابلة للتبديل بتتحقن في `ComputerPlayer`. |

## شكل المشروع

```
Tic_Tac_Toe_Game/
├── src/                  كود اللعبة
│   ├── Board.h / .cpp         البورد 3×3، التحقق من الحركة، كشف الفوز والتعادل
│   ├── Player.h / .cpp        الكلاس المجرد (الاسم، الرمز، getMove)
│   ├── HumanPlayer.h / .cpp   بيقرا الحركة من الكيبورد ويتحقق منها
│   ├── ComputerPlayer.h / .cpp لاعب بيسند الحركة لاستراتيجية
│   ├── Strategy.h             واجهة الاستراتيجية
│   ├── RandomStrategy.h / .cpp
│   ├── MediumStrategy.h / .cpp
│   ├── MinimaxStrategy.h / .cpp
│   ├── Scoreboard.h / .cpp    النقاط بين الجولات
│   ├── Game.h / .cpp          القوائم ودورة اللعب ونتيجة الجولة
│   └── main.cpp               نقطة البداية
├── tests/
│   ├── tests.cpp              اختبارات آلية (47 حالة)
│   └── TEST_RESULTS.txt       نتيجة آخر تشغيل
├── docs/
│   ├── UML_Class_Diagram.md   مخطط الكلاسات (Mermaid، بيتعرض على جيت هاب)
│   ├── UML_Class_Diagram.png  نفس المخطط كصورة للتقرير
│   ├── Minimax_Explanation.md شرح خوارزمية Minimax
│   ├── Test_Cases.md          حالات الاختبار ونتايجها
│   └── OOP_Design.md          مكان كل مبدأ كائني في الكود
└── gui/                  واجهة Qt اختيارية، غير مكتملة (النسخة المقدمة هي الكونسول)
```

## البيلد والتشغيل

على لينكس أو ماك أو WSL:

```bash
g++ -std=c++17 src/*.cpp -o tictactoe
./tictactoe
```

على ويندوز مع MSYS2 / MinGW:

```bash
g++ -std=c++17 src/board.cpp src/player.cpp src/humanplayer.cpp src/computerplayer.cpp src/strategy.cpp src/randomstrategy.cpp src/mediumstrategy.cpp src/minimaxstrategy.cpp src/scoreboard.cpp src/game.cpp src/main.cpp -o TicTacToe.exe
TicTacToe.exe
```

`src/*.cpp` بيشتغل على لينكس وماك بس، عشان كده قايمة الملفات مكتوبة بالكامل لويندوز.

## تشغيل الاختبارات

```bash
g++ -std=c++17 -Isrc src/board.cpp src/player.cpp src/humanplayer.cpp src/computerplayer.cpp \
    src/strategy.cpp src/randomstrategy.cpp src/mediumstrategy.cpp src/minimaxstrategy.cpp \
    src/scoreboard.cpp tests/tests.cpp -o tests
./tests
```

آخر تشغيل مسجل: **47 نجحوا، 0 فشلوا** (النتيجة في `tests/TEST_RESULTS.txt`).

## ملاحظات

- المشروع بيستخدم C++17 والمكتبة القياسية بس.
- واجهة Qt ات بدأت ومكملتش، فالنسخة المقدمة هي نسخة الكونسول، وده مسموح في التكليف. ملفات الواجهة الفاضية موجودة في `gui/` للرجوع.
- القيود المعروفة مكتوبة في آخر `docs/Test_Cases.md`.
