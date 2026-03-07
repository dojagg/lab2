#pragma once

#define MAX 15
struct AddressA {                                                // структура для адреса типа 1 (Минск)
	char street[MAX];
	char house[MAX];
	int apartment;
};
struct AddressB {                                                // структура для адреса типа 2 (областной центр)
	char city[MAX];
	char street[MAX];
	char house[MAX];
	int apartment;
};
struct AddressC {                                                // структура для адреса типа 3 (область, район, город)
	char oblast[MAX];
	char rayon[MAX];
	char city[MAX];
	char street[MAX];
	char house[MAX];
	int apartment;
};
struct AddressD {                                                // структура для адреса типа 4 (деревня)
	char oblast[MAX];
	char rayon[MAX];
	char village[MAX];
	char house[MAX];
};
struct student
{
	char name[MAX];                                               // имя студента
	char surname[MAX];                                            // фамилия студента
	int age;                                                      // возраст студента
	char spec[MAX];                                               // специальность студента
	int kurs;                                                     // курс обучения
	int address_type;                                             // тип адреса (1-4)
	void(*output_value)(student*);                                // указатель на функцию вывода адреса
	union {                                                   // объединение для разных типов адресов
		struct AddressA a;
		struct AddressB b;
		struct AddressC c;
		struct AddressD d;
	} addr;

};

void input(int* num, student* ptr);                              // функция ввода данных о студентах
student* create_ptr(int amount);                                 // функция создания массива структур
int input_num();                                                 // функция для ввода количества
void output(student** filt);                                     // функция вывода отфильтрованных данных
void choose_sort(student** filt, int amount, student* ptr);     // функция выбора варианта сортировки
void sort_var();                                                 // функция вывода меню сортировки
void output4(student* ptr);                                      // функция вывода адреса типа 4 (деревня)
void output1(student* ptr);                                      // функция вывода адреса типа 1 (Минск)
void output2(student* ptr);                                      // функция вывода адреса типа 2 (областной центр)
void output3(student* ptr);                                      // функция вывода адреса типа 3 (область, район, город)
student** create_arr_ptr(int amount, student* ptr);             // функция создания массива указателей
void filt_by_firstlet(student** filt, char letter);             // фильтр по первой букве фамилии
void filt_by_age(student** filt);                                // фильтр по возрасту (совершеннолетие)
void filt_by_kurs(student** filt, int cur_kurs);                // фильтр по курсу
void filt_by_spec(student** filt, char* spec);                  // фильтр по специальности
void filt_by_address_type(student** filt, int type);             // фильтр по месту проживания
void clear_filt(student** filt, int amount, student* ptr);      // очистка фильтра (восстановление списка)
void if_filt_free(student** filt);                               // если нет подходящих студентов
void input_stud_info(student* ptr, int i);                       // ввод общей информации о студенте
void check_for_empty_str(char* str);
void check_diap(int *n, int min, int max);
void check_num(int *num);
void clear_buffer();