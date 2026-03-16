#include <iostream>
#include <algorithm>
#include <functional>

// Функтор - класс который содержит перегруженный оператор ()
// и объекты которого могут быть вызваны для полезной работы в роли функций
class Multiply {
public:
    int operator()(int a, int b) {
        return a + b;
    }
};

int Summ(int a, int b) {
    return a + b;
}

int Substuct(int tapok, int b) {
    return tapok - b;
}

int AbstructWorker(int a, int b, int (*p_func)(int, int)) {
    return p_func(a, b);
}

int AbsWorkerFunct(int a, int b, std::function<int(int,int)> p_fun) {
    return p_fun(a, b);
}

class Human {
public:
    int age;
    char name[55];
    double heigth;
    double weigth;

};

bool IsLess(const Human& left, const Human& right) {
    return left.weigth < right.weigth;
}


int main()
{
    std::cout << "Summ func place here - " << Summ << '\n';
    std::cout << "Substuct func place here - " << Substuct << '\n';
    // () - оператор для вызова функции
    // имя функции - указатель на её местоположения
    // ...
    // указатель на функцию -  способ хранения и передачи функций 
    //                         между блоками кода

    //int (*p_func)(int, int);
    //int ()(int,int)
    
    std::cout << "1 + 1 = " << AbstructWorker(1, 1, Summ) << '\n';

    //p_func = Substuct;
    std::cout << "10 - 1 = " << AbstructWorker(10, 1, Substuct) << '\n';

    

    std::cout << "10 * 2 = " << AbstructWorker(10, 2, 
        [](int a, int b) {return a * b; }
        ) << '\n';
    // проблемма - истинные функторы нельза передавать по указателю 
    // на функцию

     //p_func = Substuct;
    std::cout << "10 - 1 = " << AbsWorkerFunct(10, 1, Substuct) << '\n';

    Multiply mult;

    std::cout << "10 * 2 = " << AbsWorkerFunct(10, 2,
        [](int a, int b) {return a * b; }
    ) << '\n';

    std::cout << "10 * 2 = " << AbsWorkerFunct(10, 2, mult) << '\n';

    Human arr[3]{
        {13,"Urrrian",2.1,55},
        {20,"Rorry",1.8,89},
        {99,"Glory",1.6,65}
    };
    //sort it;
    std::sort(arr, arr + 3, IsLess);
    // для того чтобы объяснить std::sotr как сравнивать людей передадим
    // функцию как аргумент

    // так как IsLess это глобальная функция то надо постараться для 
    // скрытия её от дальнейшего использования или мотивации её существования
    // если болеее она в проекте не нужна.
    
    //sort - алгоритм сортировки
    std::sort(
        arr, //откуда начинается сортировка(всегла указатель или итератор)
        arr + 3, //где заканиивать сортировку
        // алгоритм для сравнения элементов
        [](const Human& left, const Human& right) 
        {
            return left.weigth < right.weigth;
        }
    );

    [/*захват контекста*/](/*аргументы*/)/*вывод типа*/ {/*тело ф-ии*/};

    auto lamb = [](int a, int b)->bool {
        if (a > b) { return true; }
        else if (b > a) { return false; }
        else { return b; }
        };

    std::function<bool(int,int)> lamb2 = [](int a, int b)->bool {
        if (a > b) { return true; }
        else if (b > a) { return false; }
        else { return b; }
        };

    // захват контекста - зона видимости для лямбда вырожения которая
    // не связана с аргументами
    int outer_val = 5;
    int outer_res = 0;

    auto lamb_ex1 = [outer_val](int a, int b){
        if (a + b > outer_val) {
            return a * b;
        }
        else {
            return a + b;
        }
        };

    int res = lamb_ex1(2, 2);
    std::cout << res << '\n';
    res = lamb_ex1(2, 6);
    std::cout << res << '\n';
    // выше захват контекста  для использования значения из родительской
    // функции. причём данные будут доступны в любой точке вызова

    auto lamb_ex2 = [&outer_res](int a, int b) {
                outer_res = a + b;
        };
    lamb_ex2(3, 3);
    std::cout << outer_res << '\n';

    // выше захват контекста по ссылке. в таком случае нам доступна опция
    // напрямую работать с захваченной переменной.
    [=]() {
        lamb_ex2(res, outer_res);
        };
    // если написать = в захвате то с лямбде доступными по пораметру будут 
    // все ранее сущетвовавшие переменные.

    [&]() {};// при & в захвате всё ранеесозданное в функции 
             // доступно по ссылке
}