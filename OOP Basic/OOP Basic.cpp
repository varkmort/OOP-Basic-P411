//что такое тип данных
// множество значений, которые могут принимать переменные,
// а так же правила размещения и чтения этой информации
// из определённых(по размеру) ячеек памяти
//
// Пользовательский тип
// Представители в c++: typedef, using, enum, union, struct,
//                      class, function, lambda
// Псевдонимы: typedef, using
// Перечисление: enum (набор целочисленных констант)
// 
// 
//

#include <iostream>

#include "./ClassHeader.hpp"

enum PhoneCode {
	rus = 7,
	usa = 1,
	kaz = 7,
	bel = 375
};

int main()
{
	BarOne obj;

	obj.PrintFive();
	obj.SetVal(5);
	obj.Print();
	obj.SetVal(8);
	obj.Print();

	BarOne::number = 9;

	std::cout << obj.number << "\n";
	obj.number = 4;
	std::cout << BarOne::number << "\n";


}
