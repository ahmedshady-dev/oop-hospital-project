# مشروع المستشفى - نسخة Qt (واجهة رسومية)

نفس برنامج المستشفى بتاع الكونسول، بس بواجهة Qt Widgets فيها جدول وبحث وأزرار.

## لو مفيش عندك Qt خالص

1. نزّل **Qt Online Installer** من: https://www.qt.io/download-qt-installer
2. اعمل حساب Qt (مجاني) وكمّل خطوات التنزيل.
3. في صفحة المكونات (Components) اختار:
   - **Qt 6.x**
   - وجواه علّم على **MinGW 64-bit** (مهم، لازم معاه MinGW)
   - و **Qt Creator** (بيجي معاه)
4. كمّل التنصيب.

## إزاي تفتح المشروع وتشغله

1. افتح **Qt Creator**.
2. من القائمة: **File → Open File or Project** واختار ملف **`hospital_qt.pro`**.
3. لما يسألك عن الـ Kit اختار **Desktop Qt 6.x MinGW 64-bit** واضغط **Configure Project**.
4. اضغط على السهم الأخضر (Run) أو **Ctrl + R**.

كده البرنامج هيشتغل.

## البرنامج بيعمل إيه

- **Add Patient**: بيفتح نافذة صغيرة فيها الاسم والسن و ID المريض والتشخيص. لما تدوس OK الصف بيظهر في الجدول على طول.
- **Add Doctor**: نفس الحكاية بس بتخصص الدكتور.
- **Search by ID**: اكتب الـ ID في الخانة واضغط **Search** (أو Enter) فالجدول بيعرض الشخص ده بس، وتحت بيظهر عدد اللي معروضين: `Showing 1 of 4 people`.
- **Show All**: بيرجع يعرض كل الناس.
- لما تختار أي صف من الجدول، تحت بيظهر كل بياناته من دالة `displayInfo()`.
- تحت خالص في عدد الناس: `People: 4`.
- لو حاولت تضيف ID موجود بالفعل، البرنامج بيقولك إنه موجود ومش بيضيفه.

## الملفات

| الملف | فيه إيه |
|---|---|
| `hospital_qt.pro` | ملف المشروع اللي بتفتحه في Qt Creator |
| `person.h` / `person.cpp` | الكلاسات `Person` و `Patient` و `Doctor` |
| `hospital.h` / `hospital.cpp` | كلاس `Hospital` اللي بيدير الناس |
| `mainwindow.h` / `mainwindow.cpp` | الشاشة الرئيسية: الجدول والأزرار والبحث |
| `addpersondialog.h` / `addpersondialog.cpp` | نافذة إضافة مريض أو دكتور |
| `main.cpp` | نقطة البداية |

## الأربع حاجات الـ OOP فين في الكود

1. **كلاس مجرد (abstract) بدوال pure virtual**: `Person` فيه `virtual QString displayInfo() const = 0;` و `virtual int getID() const = 0;` في `person.h`، ومينفعش تعمل منه object.
2. **الوراثة (inheritance)**: `Patient : public Person` و `Doctor : public Person`، وكل واحد فيهم بيضيف بياناته هو.
3. **البوليمورفيزم (polymorphism)**: `Hospital` بيحفظ `std::vector<Person *>` فيه مرضى ودكاترة مع بعض، وبيتكلم معاهم كلهم من خلال `Person*`. ولما الشاشة بتعرض بيانات شخص بتنده `displayInfo()` من خلال `Person*` فبتنفذ النسخة بتاعة النوع الحقيقي.
4. **الـ virtual destructor والتنضيف**: `virtual ~Person();` في الكلاس الأساسي، و`Hospital::~Hospital()` بيعمل `delete` لكل عنصر من خلال `Person*`، فده اللي بيخلي الحذف صح ومفيهوش memory leak.

## ملاحظات

- الكود اتكمبايل واتشغل فعلاً على Qt 5.15.3 من غير أي أخطاء ولا تحذيرات (بـ `-Wall -Wextra`)، ومستخدم Qt Widgets عادي يعني المفروض يشتغل زي ما هو على Qt 6 مع MinGW على ويندوز.
- لو حبيت تغير أي حاجة (تعديل بيانات، حذف شخص، ترجمة الواجهة للعربي) قولي وأنا أظبطها.
