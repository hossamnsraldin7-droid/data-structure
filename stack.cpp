#include <iostream>
#include <cstdio>
using namespace std;


/*
 stack >> هيكل بيانات بيشتغل بمبدأ LIFO (Last In First Out)
 اي ان اخر عنصر دخل هو اول عنصر يخرج , زي طبق فوق طبق ,مينفعش تشيل الطبق اللي تحت قبل اللي فوق

  array >> مجموعة من الخانات المتتالية ف الذاكرة , كل خانة ليها رقم (انديكس) بيبدأ من الصفر
  انشاءه : datatype array_name[size]

  top >> متغير بيشاور ع اخر عنصر دخل ف الستاك يعني انديكس بتاعه
  - لما الستاك يكون فاضي بتكون قيمته  -1 لانه مفيش اي خانة مستخدمة
  - لما الستاك يتملي بتكون قيمته  الماكس ناقص واحد  اخر خانة ف المصفوفة

  Constructor : تتنفذ تلقائيًا لما بنعمل كائن من الكلاس الخاص بنا وبتكون بتحمل نفس اسم الكلاس
  اي انه عند تنفيذ السطر
  Stack s;
  بيتم تنفيذ الدالة تلقائيا

  #define >> بيستبدل الكلمة بالتعبير اللي بعدها قبل ما الكود يتترجم

*/

const int MAX_SIZE = 5;

#define empty (top == -1)
#define full  (top == MAX_SIZE - 1)

class stack {
    int arr[MAX_SIZE];
    int top;

public:
    stack() { top = -1; }

    void push(int ele) {
        /*
        1.(Overflow) التأكد من ان الستاك ليس ممتلئا عشان منعملش 
        2. نزود التوب ب مقدار واحد عشان نشاور ع خانة الجديدة
        3. وضع القيمة ف الخانة اللي بقى التوب بيشاور عليها
        */

        if (full) { cout << "Stack is full\n"; return; }
        top++;
        arr[top] = ele;
    }

    void pop() {
        /*
        1.(underflow) التأكد من ان الستاك ليس ممتلئا عشان منعملش
        2. انقاص قيمة التوب ب مقدار واحد .مما يؤدي الى حذف العنصر الذي ف المقدمة
        */

        if (empty) { cout << "Stack is empty\n"; return; }
        top--;
    }

    void display() {
        /*
          1. التأكد من ان الستاك ليس فارغا
          2. نعمل لوب تبدأ من (التوب) و تنزل لحد اخر خانة واللي فيها التوب ب صفر 
          3. طباعة القيمة ف كل دورة
          4. استخدمنا متغير المتغير اللي ف اللوب ومحركناش التوب نفسه عشان منضيعش مكان التوب
        */

        if (empty) { printf(" stack is empty \n"); return; }
        for (int i = top; i >= 0; i--) {
            cout << arr[i] << " ";
        } cout << "\n";
    }

    int peek() {
        /*
         1. التأكد من ان الستاك ليس فارغا
         2. ارجاع القيمة اللي ف القمة من غير ما نشيلها
         
        */

        if (empty) { cout << "Stack is empty\n"; return -1; }
        return arr[top];
    }

    int size() {
        /*
         الحجم (عدد العناصر) يساوي التوب زائد واحد 
        */
        return top + 1;
    }
};

int main() {

    stack s;

    s.push(10);
    s.push(20);
    s.push(30);

    s.display();                                    

    cout << "Top = " << s.peek() << "\n";          

    s.pop();
    s.display();                                    

    cout << "Size = " << s.size() << "\n";         

    s.pop();
    s.pop();
    s.pop();                                       

    s.display();                                    

}