#include <stdio.h>                                           
#include <stdlib.h>
#define MAX 15                                                   // максимальное кол-во символов в названии
#include "header.h"
#include <locale.h>
#define AGE 18                                                   // совершеннолетие
#include <string.h>

void input(int* num, student* ptr)                               // функция ввода данных о студентах
{

	printf("Заполните данные о %d студентах", *num);            // вывод информации о количестве студентов

	for (int i = 0; i < *num; i++)                               // цикл по всем студентам
	{
		printf("\nЗаполните информацию о %d студенте:", i + 1);
		printf("\nВведите имя студента - ");
		scanf_s("%s", ptr[i].name, MAX + 1);                       // ввод имени с ограничением длины
		printf("Введите фамилию студента - ");
		scanf_s("%s", ptr[i].surname, MAX + 1);                  // ввод фамилии
		printf("Введите возраст студента - ");
		scanf_s("%d", &ptr[i].age);                              // ввод возраста
		printf("Введите специальность студента - ");
		scanf_s("%s", ptr[i].spec, MAX + 1);                     // ввод специальности
		printf("Введите курс студента - ");
		scanf_s("%d", &ptr[i].kurs);                             // ввод курса

		printf("\nВведите данные о месте проживания студента: ");
		printf("\n1) Минск, ул. ..., д. ..., кв. ...;");
		printf("\n2) область, город ..., ул. ..., д. ..., кв.");
		printf("\n3) область ..., район .., город..., ул. ., д...., кв....;");
		printf("\n4) область ..., район ..., деревня ..., дом ...");

		printf("\nВыберите один из предложенных вариантов - ");
		scanf_s("%d", &ptr[i].address_type);                     // выбор типа адреса

		switch (ptr[i].address_type)                             // обработка разных типов адреса
		{
		case 1:                                                  // Минск, улица, дом, квартира
			printf("Введите название улицы - ");
			scanf_s("%s", ptr[i].addr.a.street, MAX + 1);
			printf("Введите номер дома - ");
			scanf_s("%s", ptr[i].addr.a.house, MAX + 1);
			printf("Введите номер квартиры - ");
			scanf_s("%d", &ptr[i].addr.a.apartment);
			ptr[i].output_value = &output1;                      // присваивание функции вывода для типа 1
			break;

		case 2:                                                  // область, город, улица, дом, квартира
			printf("Введите название города - ");
			scanf_s("%s", ptr[i].addr.b.city, MAX + 1);
			printf("Введите название улицы - ");
			scanf_s("%s", ptr[i].addr.b.street, MAX + 1);
			printf("Введите номер дома - ");
			scanf_s("%s", ptr[i].addr.b.house, MAX + 1);
			printf("Введите номер квартиры - ");
			scanf_s("%d", &ptr[i].addr.b.apartment);
			ptr[i].output_value = &output2;                      // присваивание функции вывода для типа 2
			break;

		case 3:                                                  // область, район, город, улица, дом, квартира
			printf("Введите название области - ");
			scanf_s("%s", ptr[i].addr.c.oblast, MAX + 1);
			printf("Введите название района - ");
			scanf_s("%s", ptr[i].addr.c.rayon, MAX + 1);
			printf("Введите название города - ");
			scanf_s("%s", ptr[i].addr.c.city, MAX + 1);
			printf("Введите название улицы - ");
			scanf_s("%s", ptr[i].addr.c.street, MAX + 1);
			printf("Введите номер дома - ");
			scanf_s("%s", ptr[i].addr.c.house, MAX + 1);
			printf("Введите номер квартиры - ");
			scanf_s("%d", &ptr[i].addr.c.apartment);
			ptr[i].output_value = &output3;                      // присваивание функции вывода для типа 3
			break;

		case 4:                                                  // область, район, деревня, дом
			printf("Введите название области - ");
			scanf_s("%s", ptr[i].addr.d.oblast, MAX + 1);
			printf("Введите название района - ");
			scanf_s("%s", ptr[i].addr.d.rayon, MAX + 1);
			printf("Введите название деревни - ");
			scanf_s("%s", ptr[i].addr.d.village, MAX + 1);
			printf("Введите номер дома - ");
			scanf_s("%s", ptr[i].addr.d.house, MAX + 1);
			ptr[i].output_value = &output4;                      // присваивание функции вывода для типа 4
			break;
		}


	}
}

void choose_sort(student** filt, int amount, student* ptr)       // функция выбора варианта сортировки
{
	int var;
	printf("\nВыберите вариант сортировки студентов - ");
	var = input_num();                                           // ввод номера варианта
	switch (var)
	{
	case 1:
		filt_by_age(filt);                                       // фильтр по возрасту
		break;

	case 2:
		char letter;
		printf("Введите первую фамилии студента для фильтра - ");
		rewind(stdin);                                           // очистка буфера ввода
		scanf_s("%c", &letter, 1);                               // ввод буквы
		filt_by_firstlet(filt, letter);                          // фильтр по первой букве фамилии
		break;

	case 3:
		int cur_kurs;
		printf("Введите номер курса для фильтра - ");
		rewind(stdin);
		scanf_s("%d", &cur_kurs);                                // ввод номера курса
		filt_by_kurs(filt, cur_kurs);                            // фильтр по курсу
		break;

	case 4:
		char spec[MAX + 1];
		printf("Введите специальность для фильтра - ");
		rewind(stdin);
		scanf_s("%s", spec, MAX + 1);                              // ввод специальности
		filt_by_spec(filt, spec);                                // фильтр по специальности
		break;

	case 5:
		filt_by_Minsk(filt);                                     // фильтр по Минску
		break;

	case 6:
		filt_by_obl_centr(filt);                                 // фильтр по областным центрам
		break;

	case 7:
		filt_by_obl(filt);                                       // фильтр по областям
		break;

	case 8:
		filt_by_village(filt);                                   // фильтр по деревням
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

	while (scanf_s("%d", &num) != 1 || num <= 0)                 // проверка корректности ввода
	{
		printf("Ошибка - введите положительное целое число: ");
		rewind(stdin);                                           // очистка буфера при ошибке
	}
	return num;                                                  // возврат введенного числа
}

void output(student** filt)                                      // функция вывода отфильтрованных данных
{
	for (int i = 0; filt[i] != NULL; i++)                        // цикл пока не встретится NULL
	{
		printf("\nИмя студента - %s", filt[i]->name);
		printf("\nФамилия студента - %s", filt[i]->surname);
		printf("\nВозраст студента - %d", filt[i]->age);
		printf("\nСпециальность студента - %s", filt[i]->spec);
		printf("\nКурс обучения - %d", filt[i]->kurs);
		filt[i]->output_value(filt[i]);                          // вызов функции вывода адреса через указатель
		printf("\n");
	}
}

void sort_var()                                                  // функция вывода меню сортировки
{
	printf("\nВарианты для выбора сортировки студентов: ");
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

void filt_by_Minsk(student** filt)                               // фильтр по Минску (тип адреса 1)
{
	int temp = 0;
	for (int i = 0; filt[i] != NULL; i++)
	{
		if ((*filt[i]).address_type == 1)                        // проверка типа адреса
		{
			filt[temp] = filt[i];
			temp++;
		}
	}
	filt[temp] = NULL;
}

void filt_by_obl_centr(student** filt)                           // фильтр по областным центрам (тип 2)
{
	int temp = 0;
	for (int i = 0; filt[i] != NULL; i++)
	{
		if ((*filt[i]).address_type == 2)
		{
			filt[temp] = filt[i];
			temp++;
		}
	}
	filt[temp] = NULL;
}

void filt_by_obl(student** filt)                                 // фильтр по областям (тип адреса 3)
{
	int temp = 0;
	for (int i = 0; filt[i] != NULL; i++)
	{
		if ((*filt[i]).address_type == 3)
		{
			filt[temp] = filt[i];
			temp++;
		}
	}
	filt[temp] = NULL;
}

void filt_by_village(student** filt)                             // фильтр по деревням (тип адреса 4)
{
	int temp = 0;
	for (int i = 0; filt[i] != NULL; i++)
	{
		if ((*filt[i]).address_type == 4)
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
	printf("\nНазвание города - Минск");
	printf("\nНазвание улицы - %s", ptr->addr.a.street);
	printf("\nНомер дома - %s", ptr->addr.a.house);
	printf("\nНомер квартиры - %d", ptr->addr.a.apartment);
}

void output2(student* ptr)                                       // функция вывода адреса типа 2 (областной центр)
{
	printf("\nНазвание города - %s", ptr->addr.b.city);
	printf("\nНазвание улицы - %s", ptr->addr.b.street);
	printf("\nНомер дома - %s", ptr->addr.b.house);
	printf("\nНомер квартиры - %d", ptr->addr.b.apartment);
}

void output3(student* ptr)                                       // функция вывода адреса типа 3 (область, район, город)
{
	printf("\nНазвание области - %s", ptr->addr.c.oblast);
	printf("\nНазвание района - %s", ptr->addr.c.rayon);
	printf("\nНазвание города - %s", ptr->addr.c.city);
	printf("\nНазвание улицы - %s", ptr->addr.c.street);
	printf("\nНомер дома - %s", ptr->addr.c.house);
	printf("\nНомер квартиры - %d", ptr->addr.c.apartment);
}

void output4(student* ptr)                                       // функция вывода адреса типа 4 (деревня)
{
	printf("\nНазвание области - %s", ptr->addr.d.oblast);
	printf("\nНазвание района - %s", ptr->addr.d.rayon);
	printf("\nНазвание деревни - %s", ptr->addr.d.village);
	printf("\nНомер дома - %s", ptr->addr.d.house);
}