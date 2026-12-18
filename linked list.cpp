#include <iostream>
#include <cstdio>
using namespace std;

/*
* 
 linked list >> مجموعة من العقد (نود) كل عقدة بتحمل قيمة و بتؤشر ع العقدة اللي بعدها
 و اخر عقدة بتكون بتأشر ع اللا شئ

 head >> مؤشر بيشاور ع اول عقدة ف القائمة , ولو القائمة فاضية بيكون بيشاور ع اللاشئ
 ومن غيره منقدرش نوصل لأي عقدة , عشان كده مينفعش نحركه ف الدوال اللي بتتنقل ف القائمة
 ,بنعمل مؤشر مؤقت  و نحركه هو بدل ال هيد

الفرق بين اللينكد ليست و المصفوفة هو ان اللينكد ليس ديناميك من خلال انه بيحجز مكان ف الذاكرة لما بيحتاج
اما المصفوفة بتقى ثابتة لاننا لازم بنحدد عدد العناصر و احنا بننشأها

*/


#define empty (head == NULL)

struct node {
    int data;
    node* next;
};

class linkedlist {
    node* head;

public:
    linkedlist() { head = NULL; }

    void insertFront(int ele) {
        /*
           1. انشاء عقدة جديدة
           2. اضافة القيمة
           3. جعل العقدة الجديدة تؤشر ع العقدة اللي مؤشر
              head
              بيشاور عليها دلوقتي
              (لو القائمة فاضية و
              head = NULL
              ف العقدة هتؤشر ع
              NULL
              وده المطلوب)
           4. تحريك مؤشر
              head
              ناحية العقدة الجديدة
        */

        node* n = new node;
        n->data = ele;
        n->next = head;
        head = n;
    }

    void insertLast(int ele) {
        /*
           1. انشاء عقدة جديدة
           2. اضافة القيمة و الاشارة الى ان اللي بعدها هو اللا شئ
           3. لو القائمة فاضية ف العقدة دي هتكون هي
              head
           4. لو فيها عناصر ف نعمل مؤشر مؤقت و نمشي بيه لحد اخر عقدة
              (اخر عقدة هي اللي مؤشرها
              next = NULL
              )
           5. نخلي مؤشر اخر عقدة
              next
              يشاور ع العقدة الجديدة
       */

        node* n = new node;
        n->data = ele;
        n->next = NULL;

        if (empty) { head = n; return; }

        node* t = head;
        while (t->next != NULL) { t = t->next; }
        t->next = n;
    }

    void insertAtPosition(int pos, int ele) {
        /*
            1. التأكد ان الموضع صحيح (مش اصغر من 1)
            2. لو الموضع = 1 ف دي نفس دالة
               insertFront
            3. نمشي بمؤشر مؤقت لحد العقدة اللي قبل الموضع المطلوب
               pos - 1
            4. لو المؤشر وصل لـ
               NULL
               قبل ما نوصل، يبقى الموضع اكبر من حجم القائمة + 1
            5. انشاء عقدة جديدة
            6. الترتيب هنا مهم جدا
               اولا: العقدة الجديدة تؤشر ع اللي بعد
               t
               ثانيا: المؤشر
               t
               يؤشر ع العقدة الجديدة
              لو عكسنا الترتيب هنفقد باقي القائمة
        */

        if (pos < 1) { cout << "Invalid position\n"; return; }
        if (pos == 1) { insertFront(ele); return; }

        node* t = head;
        for (int i = 1; i < pos - 1 && t != NULL; i++) { t = t->next; }

        if (t == NULL) { cout << "Invalid position\n"; return; }

        node* n = new node;
        n->data = ele;
        n->next = t->next;
        t->next = n;
    }

    void deleteFirst() {
        /*
        1. التأكد من ان القائمة ليست فارغة
        2. head انشاء مؤشر يأخذ عنوان 
        3. جعل ال هيد يؤشر ع اللي بعده
        4. (ازالة المؤشر الجديد (العقدة القديمة
           لو القائمة كان فيها عقدة واحدة , ال هيد هيبقى لاشئ تلقائيا
        */

        if (empty) { cout << "List is empty\n"; return; }
        node* t = head;
        head = head->next;
        delete t;
    }

    void deleteLast() {
     
        /*
          1. التأكد من ان القائمة ليست فارغة
          2. لو فيها عقدة واحدة بس ف نمسحها ونخلي
             head = NULL
          3. لو فيها اكتر، نمشي بمؤشر لحد العقدة اللي قبل الاخيرة
             يعني العقدة اللي بعد اللي بعدها بيساوي اللاشئ
             عشان لازم نغير مؤشر
             next
             بتاعتها لـ
             NULL
             بعد مسح الاخيرة
             ومنقدرش نرجع لورا لان القائمة ف اتجاه واحد بس
          4. مسح العقدة الاخيرة
          5. جعل مؤشر العقدة اللي قبلها
                 next = NULL
        */

        if (empty) { cout << "List is empty\n"; return; }

        if (head->next == NULL) { delete head; head = NULL; return; }

        node* t = head;
        while (t->next->next != NULL) { t = t->next; }
        delete t->next;
        t->next = NULL;
    }

    void deleteAtPosition(int pos) {
        /*
        1. التأكد من ان القائمة ليست فارغة و الموضع صحيح
        2. deleteFirst لو الموضع = 1 ف دي نفس 
        3. (pos - 1) نمشي بمؤشر مؤقت لحد العقدة اللي قبل الموضع المطلوب 
        4. لو المؤشر او اللي بعده يساوي اللاشئ , يبقى الموضع اكبر من حجم القائمة
        5. (del) نحفظ العقدة اللي هنمسحها ف مؤشر 
        6. (t->next = del->next) نوصل اللي قبلها باللي بعدها 
        7. del نمسح ال
           // لازم نوصل الاول قبل ما نمسح , عشان منفقدش باقي القائمة //
        */

        if (empty) { cout << "List is empty\n"; return; }
        if (pos < 1) { cout << "Invalid position\n"; return; }
        if (pos == 1) { deleteFirst(); return; }

        node* t = head;
        for (int i = 1; i < pos - 1 && t != NULL; i++) { t = t->next; }

        if (t == NULL || t->next == NULL) { cout << "Invalid position\n"; return; }

        node* del = t->next;
        t->next = del->next;
        delete del;
    }

    int search(int ele) {
        /*
        1. (عمل متغير للموضع بقيمة ابتدائية = 1 (لان اول عقدة موضعها 1
        2. head انشاء مؤشر يأخذ قيمة ال
        3. نعمل لوب تفضل شغالة لحد ما المؤشر يبقى بيشاور ع اللا شئ
        4. لو القيمة اللي ف العقدة = القيمة المطلوبة نرجع الموضع
        5. غير كده نزود الموضع بواحد و نحرك المؤشر ناحية اللي بعده
        6. (لو اللوب خلصت من غير ما نلاقي , نرجع -1 (يعني مش موجود
        */

        int pos = 1;
        node* t = head;
        while (t != NULL) {
            if (t->data == ele) { return pos; }
            pos++;
            t = t->next;
        }
        return -1;
    }

    void display() {
        /*
          1. التأكد من ان القائمة ليست فارغة
          2. head انشاء مؤشر يأخذ عنوان ال
          3. نعمل لوب تفضل شغالة لحد ما المؤشر اللي عملناه يبقى  بيشاور ع اللا شئ
          و مستخدمناش ال هيد نفسها عشان منضيعش القائمة
          4. طباعة القيمة اللي اكتسبها المؤشر
          5. تحريك المؤشر ناحية اللي بعده
        */

        if (empty) { printf(" list is empty \n"); return; }
        node* t = head;
        while (t != NULL) {
            cout << t->data << " ";
            t = t->next;
        } cout << "\n";
    }
};

int main() {

    linkedlist l;

    l.insertFront(20);
    l.insertFront(10);
    l.insertLast(40);
    l.insertAtPosition(3, 30);

    l.display();                                  

    cout << "30 at position " << l.search(30) << "\n";   
    cout << "99 -> " << l.search(99) << "\n";           

    l.deleteFirst();
    l.display();                                   

    l.deleteLast();
    l.display();                                    

    l.insertAtPosition(2, 25);
    l.display();                                    

    l.deleteAtPosition(2);
    l.display();                                   
}