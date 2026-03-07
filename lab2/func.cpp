#include <stdio.h>                                           
#include <stdlib.h>
#define MAX 15                                                   // максимальное кол-во символов в названии
#include "header.h"
#include <locale.h>
#define AGE 18                                                   // совершеннолетие
#include <string.h>
#define MINSK 1                                                  // константа для типа адреса "Минск"
#define OBL_CENTR 2                                              // константа для типа адреса "областной центр"
#define OBL 3                                                    // константа для типа адреса "область"
#define VILLAGE 4                                                // константа для типа адреса "деревня"
#define MIN_ADDRESS 1                                            // минимальный тип адреса
#define MAX_ADDRESS 4                                            // максимальный тип адреса
#define MIN_AGE 16                                               // минимальный возраст студента
#define MAX_AGE 50                                               // максимальный возраст студента
#define MIN_KURS 1                                               // минимальный курс
#define MAX_KURS 5                                               // максимальный курс
#define MIN_VAR 1                                                // минимальный вариант меню
#define MAX_VAR 9                                                // максимальный вариант меню

void input(int* num, student* ptr)                               // функция ввода данных о студентах
{

	printf("Заполните данные о %d студентах", *num);            // вывод информации о количестве студентов

	for (int i = 0; i < *num; i++)                               // цикл по всем студентам
	{
		input_stud_info(ptr, i);                                 // ввод основной информации о студенте

		printf("\nВведите данные о месте проживания студента: ");
		printf("\n1) Минск, ул. ..., д. ..., кв. ...;");
		printf("\n2) область, город ..., ул. ..., д. ..., кв.");
		printf("\n3) область ..., район .., город..., ул. ., д...., кв....;");
		printf("\n4) область ..., район ..., деревня ..., дом ...");

		printf("\nВыберите один из предложенных вариантов - ");
		scanf_s("%d", &ptr[i].address_type);                     // выбор типа адреса
		check_diap(&ptr[i].address_type, MIN_ADDRESS, MAX_ADDRESS); // проверка диапазона

		switch (ptr[i].address_type)                             // обработка разных типов адреса
		{
		case 1:                                                  // Минск, улица, дом, квартира
			printf("Введите название улицы - ");
			scanf_s("%s", ptr[i].addr.a.street, MAX + 1);
			check_for_empty_str(ptr[i].addr.a.street);           // проверка на пустую строку

			printf("Введите номер дома - ");
			scanf_s("%s", ptr[i].addr.a.house, MAX + 1);
			check_for_empty_str(ptr[i].addr.a.house);            // проверка на пустую строку

			printf("Введите номер квартиры - ");
			check_num(&ptr[i].addr.a.apartment);                 // ввод и проверка номера квартиры
			ptr[i].output_value = &output1;                      // присваивание функции вывода для типа 1
			break;

		case 2:                                                  // область, город, улица, дом, квартира
			printf("Введите название города - ");
			scanf_s("%s", ptr[i].addr.b.city, MAX + 1);
			check_for_empty_str(ptr[i].addr.b.city);             // проверка на пустую строку

			printf("Введите название улицы - ");
			scanf_s("%s", ptr[i].addr.b.street, MAX + 1);
			check_for_empty_str(ptr[i].addr.b.street);           // проверка на пустую строку

			printf("Введите номер дома - ");
			scanf_s("%s", ptr[i].addr.b.house, MAX + 1);
			check_for_empty_str(ptr[i].addr.b.house);            // проверка на пустую строку

			printf("Введите номер квартиры - ");
			check_num(&ptr[i].addr.b.apartment);                 // ввод и проверка номера квартиры
			ptr[i].output_value = &output2;                      // присваивание функции вывода для типа 2
			break;

		case 3:                                                  // область, район, город, улица, дом, квартира
			printf("Введите название области - ");
			scanf_s("%s", ptr[i].addr.c.oblast, MAX + 1);
			check_for_empty_str(ptr[i].addr.c.oblast);           // проверка на пустую строку

			printf("Введите название района - ");
			scanf_s("%s", ptr[i].addr.c.rayon, MAX + 1);
			check_for_empty_str(ptr[i].addr.c.rayon);            // проверка на пустую строку

			printf("Введите название города - ");
			scanf_s("%s", ptr[i].addr.c.city, MAX + 1);
			check_for_empty_str(ptr[i].addr.c.city);             // проверка на пустую строку

			printf("Введите название улицы - ");
			scanf_s("%s", ptr[i].addr.c.street, MAX + 1);
			check_for_empty_str(ptr[i].addr.c.street);           // проверка на пустую строку

			printf("Введите номер дома - ");
			scanf_s("%s", ptr[i].addr.c.house, MAX + 1);
			check_for_empty_str(ptr[i].addr.c.house);            // проверка на пустую строку

			printf("Введите номер квартиры - ");
			check_num(&ptr[i].addr.c.apartment);                 // ввод и проверка номера квартиры
			ptr[i].output_value = &output3;                      // присваивание функции вывода для типа 3
			break;

		case 4:                                                  // область, район, деревня, дом
			printf("Введите название области - ");
			scanf_s("%s", ptr[i].addr.d.oblast, MAX + 1);
			check_for_empty_str(ptr[i].addr.d.oblast);           // проверка на пустую строку

			printf("Введите название района - ");
			scanf_s("%s", ptr[i].addr.d.rayon, MAX + 1);
			check_for_empty_str(ptr[i].addr.d.rayon);            // проверка на пустую строку

			printf("Введите название деревни - ");
			scanf_s("%s", ptr[i].addr.d.village, MAX + 1);
			check_for_empty_str(ptr[i].addr.d.village);          // проверка на пустую строку

			printf("Введите номер дома - ");
			scanf_s("%s", ptr[i].addr.d.house, MAX + 1);
			check_for_empty_str(ptr[i].addr.d.house);            // проверка на пустую строку
			ptr[i].output_value = &output4;                      // присваивание функции вывода для типа 4
			break;
		}
	}
}

void choose_sort(student** filt, int amount, student* ptr)       // функция выбора варианта сортировки
{
	int var;
	printf("\n\nВыберите вариант для выбора студентов - ");
	var = input_num();                                           // ввод номера варианта
	check_diap(&var, MIN_VAR, MAX_VAR);                          // проверка диапазона

	switch (var)
	{
	case 1:
		filt_by_age(filt);                                       // фильтр по возрасту
		break;

	case 2:
		char letter;
		printf("Введите первую букву фамилии студента для фильтра - ");
		clear_buffer();                                          // очистка буфера ввода
		scanf_s("%c", &letter, 1);                               // ввод буквы
		filt_by_firstlet(filt, letter);                          // фильтр по первой букве фамилии
		break;

	case 3:
		int cur_kurs;
		printf("Введите номер курса для фильтра - ");
		clear_buffer();                                          // очистка буфера ввода
		scanf_s("%d", &cur_kurs);                                // ввод номера курса
		check_diap(&cur_kurs, MIN_KURS, MAX_KURS);               // проверка диапазона
		filt_by_kurs(filt, cur_kurs);                            // фильтр по курсу
		break;

	case 4:
		char spec[MAX + 1];
		printf("Введите специальность для фильтра - ");
		clear_buffer();                                          // очистка буфера ввода
		scanf_s("%s", spec, MAX + 1);                            // ввод специальности
		check_for_empty_str(spec);                               // проверка на пустую строку
		filt_by_spec(filt, spec);                                // фильтр по специальности
		break;

	case 5:
		filt_by_address_type(filt, MINSK);                       // фильтр по Минску
		break;

	case 6:
		filt_by_address_type(filt, OBL_CENTR);                   // фильтр по областным центрам
		break;

	case 7:
		filt_by_address_type(filt, OBL);                         // фильтр по областям
		break;

	case 8:
		filt_by_address_type(filt, VILLAGE);                     // фильтр по деревням
		break;

	case 9:
		clear_filt(filt, amount, ptr);                           // очистка фильтра
		break;
	}

}

student* create_ptr(int amount)                                  // функция создания массива структур
{
	student* ptr = (student*)malloc(amount * sizeof(student));  // выделение памяти под массив структур
	if (ptr == NULL)                                             // проверка выделения памяти
	{
		exit(1);                                                 // аварийное завершение при ошибке
	}
	return ptr;
}

int input_num()                                                  // функция для ввода количества
{
	int num;
	check_num(&num);                                             // ввод и проверка числа
	return num;                                                  // возврат введенного числа
}

void output(student** filt)                                      // функция вывода отфильтрованных данных в виде таблицы
{
	printf("\n|  N | Имя            | Фамилия        | Возр | Специальность   | Курс | Адрес");

	for (int i = 0; filt[i] != NULL; i++)                        // цикл пока не встретится NULL
	{
		printf("\n| %2d | %-14s | %-14s | %4d | %-15s | %4d | ",
			i + 1,
			filt[i]->name,
			filt[i]->surname,
			filt[i]->age,
			filt[i]->spec,
			filt[i]->kurs);

		filt[i]->output_value(filt[i]);                          // вызов функции вывода адреса через указатель
	}

}

void sort_var()                                                  // функция вывода меню сортировки
{
	printf("\n                     МЕНЮ ВЫБОРА СОРТИРОВКИ СТУДЕНТОВ                       \n");
	printf("\n1.Вывести всех совершеннолетних студентов");
	printf("\n2.Вывод студентов с фамилией, начинающейся с буквы(ввести букву)");
	printf("\n3.Вывести студентов n-ого курса(ввести курс)");
	printf("\n4.Вывести студентов некоторой специальности(ввести специальность)");
	printf("\n5.Вывести студентов, проживающих в Минске");
	printf("\n6.Вывести студентов, проживающих в областных центрах");
	printf("\n7.Вывести студентов, проживающих в областях");
	printf("\n8.Вывести студентов, проживающих в деревнях");
	printf("\n9.Очистить фильтр");
}

student** create_arr_ptr(int amount, student* ptr)               // функция создания массива указателей
{
	student** filt = (student**)calloc(amount + 1, sizeof(student*));  // выделение памяти с обнулением
	if (filt == NULL)                                             // проверка выделения памяти
	{
		exit(1);
	}
	for (int i = 0; i < amount; i++)                             // заполнение массива указателей
	{
		filt[i] = &ptr[i];
	}
	filt[amount] = NULL;                                         // признак конца массива
	return filt;
}

void filt_by_firstlet(student** filt, char letter)               // фильтр по первой букве фамилии
{
	int temp = 0;                                                // временная переменная для перезаписи
	for (int i = 0; filt[i] != NULL; i++)                        // проход по текущему фильтру
	{
		if ((*filt[i]).surname[0] == letter)                     // проверка первой буквы
		{
			filt[temp] = filt[i];                                // перезапись подходящих элементов
			temp++;
		}
	}
	filt[temp] = NULL;                                           // установка конца массива
}

void filt_by_age(student** filt)                                 // фильтр по возрасту (совершеннолетие)
{
	int temp = 0;
	for (int i = 0; filt[i] != NULL; i++)
	{
		if ((*filt[i]).age >= AGE)                               // проверка возраста
		{
			filt[temp] = filt[i];
			temp++;
		}
	}
	filt[temp] = NULL;
}

void filt_by_kurs(student** filt, int cur_kurs)                  // фильтр по курсу
{
	int temp = 0;
	for (int i = 0; filt[i] != NULL; i++)
	{
		if ((*filt[i]).kurs == cur_kurs)                         // проверка курса
		{
			filt[temp] = filt[i];
			temp++;
		}
	}
	filt[temp] = NULL;
}

void filt_by_spec(student** filt, char* spec)                    // фильтр по специальности
{
	int temp = 0;
	for (int i = 0; filt[i] != NULL; i++)
	{
		if (strcmp((*filt[i]).spec, spec) == 0)                  // сравнение строк специальности
		{
			filt[temp] = filt[i];
			temp++;
		}
	}
	filt[temp] = NULL;
}

void filt_by_address_type(student** filt, int type)              // фильтр по месту проживания
{
	int temp = 0;
	for (int i = 0; filt[i] != NULL; i++)
	{
		if ((*filt[i]).address_type == type)                     // проверка типа адреса
		{
			filt[temp] = filt[i];
			temp++;
		}
	}
	filt[temp] = NULL;
}

void clear_filt(student** filt, int amount, student* ptr)        // очистка фильтра (восстановление списка)
{
	for (int i = 0; i < amount; i++)                             // восстановление всех указателей
	{
		filt[i] = &ptr[i];
	}
	filt[amount] = NULL;                                         // установка конца массива
}

void output1(student* ptr)                                       // функция вывода адреса типа 1 (Минск)
{
	printf("Минск, ул.%s, д.%s, кв.%d",
		ptr->addr.a.street, ptr->addr.a.house, ptr->addr.a.apartment);
}

void output2(student* ptr)                                       // функция вывода адреса типа 2 (областной центр)
{
	printf("%s, ул.%s, д.%s, кв.%d",
		ptr->addr.b.city, ptr->addr.b.street,
		ptr->addr.b.house, ptr->addr.b.apartment);
}

void output3(student* ptr)                                       // функция вывода адреса типа 3 (область, район, город)
{
	printf("%s обл., %s р-н, %s, ул.%s, д.%s, кв.%d",
		ptr->addr.c.oblast, ptr->addr.c.rayon, ptr->addr.c.city,
		ptr->addr.c.street, ptr->addr.c.house, ptr->addr.c.apartment);
}

void output4(student* ptr)                                       // функция вывода адреса типа 4 (деревня)
{
	printf("%s обл., %s р-н, д.%s, д.%s",
		ptr->addr.d.oblast, ptr->addr.d.rayon,
		ptr->addr.d.village, ptr->addr.d.house);
}

void if_filt_free(student** filt)                                // проверка наличия студентов после фильтрации
{
	if (filt[0] == NULL)                                         // если первый элемент NULL - студентов нет
	{
		printf("\nПодходящих студентов не найдено! Очистите фильтр для дальнейшей выборки!");
	}
	else
	{
		output(filt);                                            // вывод отфильтрованных данных
	}
}

void input_stud_info(student* ptr, int i)                        // ввод основной информации о студенте
{
	printf("\nЗаполните информацию о %d студенте:", i + 1);
	printf("\nВведите имя студента - ");
	scanf_s("%s", ptr[i].name, MAX + 1);                         // ввод имени 
	check_for_empty_str(ptr[i].name);                            // проверка на пустую строку

	printf("Введите фамилию студента - ");
	scanf_s("%s", ptr[i].surname, MAX + 1);                      // ввод фамилии
	check_for_empty_str(ptr[i].surname);                         // проверка на пустую строку

	printf("Введите возраст студента - ");
	scanf_s("%d", &ptr[i].age);                                  // ввод возраста
	check_diap(&ptr[i].age, MIN_AGE, MAX_AGE);                   // проверка диапазона

	printf("Введите специальность студента - ");
	scanf_s("%s", ptr[i].spec, MAX + 1);                         // ввод специальности
	check_for_empty_str(ptr[i].spec);                            // проверка на пустую строку

	printf("Введите курс студента - ");
	scanf_s("%d", &ptr[i].kurs);                                 // ввод курса
	check_diap(&ptr[i].kurs, MIN_KURS, MAX_KURS);                // проверка диапазона
}

void check_for_empty_str(char* str)                              // проверка строки на пустоту
{
	while (strlen(str) == 0)                                     // пока строка пустая
	{
		printf("Ошибка! Строка должна содержать от 1 до %d символов. Введите строку: ", MAX);
		clear_buffer();                                          // очистка буфера ввода
		scanf_s("%s", str, MAX + 1);                             // повторный ввод
	}
}

void check_diap(int* n, int min, int max)                        // проверка числа на диапазон
{
	while (*n < min || *n > max)                                 // пока число вне диапазона
	{
		printf("Ошибка! Значение должно находиться в диапазоне от %d до %d. Введите подходящее число - ", min, max);
		clear_buffer();                                          // очистка буфера ввода
		scanf_s("%d", n);                                        // повторный ввод
	}
}

void check_num(int* num)                                         // проверка на положительное число
{
	while (scanf_s("%d", num) != 1 || *num <= 0)                 // пока ввод некорректен
	{
		printf("Ошибка - введите целое, положительное целое число: ");
		clear_buffer();                                          // очистка буфера ввода
	}
}

void clear_buffer()                                              // очистка буфера ввода
{
	int c;
	while ((c = getchar()) != '\n' && c != EOF);                 // читаем и отбрасываем символы до конца строки
}