#include <iostream>
#include <string>
#include <vector>
#include <random>

///	Задание
///		Для демонстрации создать програму генерации
///		зверей в звининец.
///		В ходе обработки зверей нужно понять голодно 
///		ли животное и покормить его если оно голодно
/// 

class Beast {
public:
	virtual bool IsHungry()const {
		return calories_ < limit_;
	}
	virtual void Feed(int calories) {
		calories_ += calories;
	}
	std::string GetName()const;
	void SetName(const std::string& new_name);
protected:
	void SetLimit(int limit) {
		limit_ = limit;
	}
private:
	int calories_;
	std::string name_;
	int limit_;
};

class BeastGarden {
public:
	BeastGarden() {
		int count = 10;
		std::mt19937 gen(std::random_device().entropy());
		std::uniform_int_distribution<int> distr(1, 2);
		data_.reserve(count);
		for (size_t i = 0; i < count; i++)
		{
			int key = distr(gen);
			if (1 == key) {
				data_.push_back(new Beast);
				//to-do: вместо Beast должен фигурировать
				//		 класс наследник нужного типа
			}
			else if (2 == key) {
				data_.push_back(new Beast);
				//to-do: вместо Beast должен фигурировать
				//		 класс наследник нужного типа
				//		 отличные от предыдущих ветвлений
			}
			// веток будет столько сколько у вас будет 
			// наследников класса beast
		}
	}

	int size()const {
		return data_.size();
	}

	Beast& operator[](int i) {
		return *(data_[i]);
	}

	Beast& operator[](int i) const {
		return *(data_[i]);
	}

private:
	std::vector<Beast*>	data_;
};

void FeedBeast(Beast& beast);

int main3() {
	BeastGarden den;
	for (size_t i = 0; i < den.size(); i++)
	{
		FeedBeast(den[i]);
	}

	return 0;
}