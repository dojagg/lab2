#include <stdio.h>                                           
#include <stdlib.h>
#define MAX 15                                                   // максимальное кол-во символов в названии
#include "header.h"
#include <locale.h>
#define AGE 18                                                   // совершеннолетие
#include <string.h>
#define MINSK 1
#define OBL_CENTR 2
#define OBL 3
#define VILLAGE 4

void input(int* num, student* ptr)                               // функция ввода данных о студентах
{

	printf("Заполните данные о %d студентах", *num);            // вывод информации о количестве студентов

	for (int i = 0; i < *num; i++)                               // цикл по всем студентам
	{
		input_stud_info(ptr, i);

		printf("\nВведите данные о месте проживания студента: ");
		printf("\n1) Минск, ул. ..., д. ..., кв. ...;");
		printf("\n2) область, город ..., ул. ..., д. ..., кв.");
		printf("\n3) область ..., район .., город..., ул. ., д...., кв....;");
		printf("\n4) область ..., район ..., деревня ..., дом ...");

		printf("\nВыберите один из предложенных вариантов - ");
		scanf_s("%d", &ptr[i].address_type);                        // выбор типа адреса
		while (ptr[i].address_type < 1 || ptr[i].address_type > 4)  // проверка диапазона
		{
			printf("Ошибка! Введите число от 1 до 4: ");
			rewind(stdin);
			scanf_s("%d", &ptr[i].address_type);
		}
		switch (ptr[i].address_type)                             // обработка разных типов адреса
		{
		case 1:                                                  // Минск, улица, дом, квартира
			printf("Введите название улицы - ");
			scanf_s("%s", ptr[i].addr.a.street, MAX + 1);
			while (strlen(ptr[i].addr.a.street) == 0)            // проверка на пустую строку
			{
				printf("Ошибка! Название улицы не может быть пустым. Введите название улицы: ");
				rewind(stdin);
				scanf_s("%s", ptr[i].addr.a.street, MAX + 1);
			}

			printf("Введите номер дома - ");
			scanf_s("%s", ptr[i].addr.a.house, MAX + 1);
			while (strlen(ptr[i].addr.a.house) == 0)              // проверка на пустую строку
			{
				printf("Ошибка! Номер дома не может быть пустым. Введите номер дома: ");
				rewind(stdin);
				scanf_s("%s", ptr[i].addr.a.house, MAX + 1);
			}

			printf("Введите номер квартиры - ");
			scanf_s("%d", &ptr[i].addr.a.apartment);
			while (ptr[i].addr.a.apartment <= 0)                   // проверка на положительное число
			{
				printf("Ошибка! Введите положительный номер квартиры: ");
				rewind(stdin);
				scanf_s("%d", &ptr[i].addr.a.apartment);
			}
			ptr[i].output_value = &output1;                      // присваивание функции вывода для типа 1
			break;

		case 2:                                                  // область, город, улица, дом, квартира
			printf("Введите название города - ");
			scanf_s("%s", ptr[i].addr.b.city, MAX + 1);
			while (strlen(ptr[i].addr.b.city) == 0)               // проверка на пустую строку
			{
				printf("Ошибка! Название города не может быть пустым. Введите название города: ");
				rewind(stdin);
				scanf_s("%s", ptr[i].addr.b.city, MAX + 1);
			}

			printf("Введите название улицы - ");
			scanf_s("%s", ptr[i].addr.b.street, MAX + 1);
			while (strlen(ptr[i].addr.b.street) == 0)              // проверка на пустую строку
			{
				printf("Ошибка! Название улицы не может быть пустым. Введите название улицы: ");
				rewind(stdin);
				scanf_s("%s", ptr[i].addr.b.street, MAX + 1);
			}

			printf("Введите номер дома - ");
			scanf_s("%s", ptr[i].addr.b.house, MAX + 1);
			while (strlen(ptr[i].addr.b.house) == 0)               // проверка на пустую строку
			{
				printf("Ошибка! Номер дома не может быть пустым. Введите номер дома: ");
				rewind(stdin);
				scanf_s("%s", ptr[i].addr.b.house, MAX + 1);
			}

			printf("Введите номер квартиры - ");
			scanf_s("%d", &ptr[i].addr.b.apartment);
			while (ptr[i].addr.b.apartment <= 0)                    // проверка на положительное число
			{
				printf("Ошибка! Введите положительный номер квартиры: ");
				rewind(stdin);
				scanf_s("%d", &ptr[i].addr.b.apartment);
			}
			ptr[i].output_value = &output2;                      // присваивание функции вывода для типа 2
			break;

		case 3:                                                  // область, район, город, улица, дом, квартира
			printf("Введите название области - ");
			scanf_s("%s", ptr[i].addr.c.oblast, MAX + 1);
			while (strlen(ptr[i].addr.c.oblast) == 0)              // проверка на пустую строку
			{
				printf("Ошибка! Название области не может быть пустым. Введите название области: ");
				rewind(stdin);
				scanf_s("%s", ptr[i].addr.c.oblast, MAX + 1);
			}

			printf("Введите название района - ");
			scanf_s("%s", ptr[i].addr.c.rayon, MAX + 1);
			while (strlen(ptr[i].addr.c.rayon) == 0)                // проверка на пустую строку
			{
				printf("Ошибка! Название района не может быть пустым. Введите название района: ");
				rewind(stdin);
				scanf_s("%s", ptr[i].addr.c.rayon, MAX + 1);
			}

			printf("Введите название города - ");
			scanf_s("%s", ptr[i].addr.c.city, MAX + 1);
			while (strlen(ptr[i].addr.c.city) == 0)                 // проверка на пустую строку
			{
				printf("Ошибка! Название города не может быть пустым. Введите название города: ");
				rewind(stdin);
				scanf_s("%s", ptr[i].addr.c.city, MAX + 1);
			}

			printf("Введите название улицы - ");
			scanf_s("%s", ptr[i].addr.c.street, MAX + 1);
			while (strlen(ptr[i].addr.c.street) == 0)                // проверка на пустую строку
			{
				printf("Ошибка! Название улицы не может быть пустым. Введите название улицы: ");
				rewind(stdin);
				scanf_s("%s", ptr[i].addr.c.street, MAX + 1);
			}

			printf("Введите номер дома - ");
			scanf_s("%s", ptr[i].addr.c.house, MAX + 1);
			while (strlen(ptr[i].addr.c.house) == 0)                  // проверка на пустую строку
			{
				printf("Ошибка! Номер дома не может быть пустым. Введите номер дома: ");
				rewind(stdin);
				scanf_s("%s", ptr[i].addr.c.house, MAX + 1);
			}

			printf("Введите номер квартиры - ");
			scanf_s("%d", &ptr[i].addr.c.apartment);
			while (ptr[i].addr.c.apartment <= 0)                       // проверка на положительное число
			{
				printf("Ошибка! Введите положительный номер квартиры: ");
				rewind(stdin);
				scanf_s("%d", &ptr[i].addr.c.apartment);
			}
			ptr[i].output_value = &output3;                      // присваивание функции вывода для типа 3
			break;

		case 4:                                                  // область, район, деревня, дом
			printf("Введите название области - ");
			scanf_s("%s", ptr[i].addr.d.oblast, MAX + 1);
			while (strlen(ptr[i].addr.d.oblast) == 0)              // проверка на пустую строку
			{
				printf("Ошибка! Название области не может быть пустым. Введите название области: ");
				rewind(stdin);
				scanf_s("%s", ptr[i].addr.d.oblast, MAX + 1);
			}

			printf("Введите название района - ");
			scanf_s("%s", ptr[i].addr.d.rayon, MAX + 1);
			while (strlen(ptr[i].addr.d.rayon) == 0)                // проверка на пустую строку
			{
				printf("Ошибка! Название района не может быть пустым. Введите название района: ");
				rewind(stdin);
				scanf_s("%s", ptr[i].addr.d.rayon, MAX + 1);
			}

			printf("Введите название деревни - ");
			scanf_s("%s", ptr[i].addr.d.village, MAX + 1);
			while (strlen(ptr[i].addr.d.village) == 0)               // проверка на пустую строку
			{
				printf("Ошибка! Название деревни не может быть пустым. Введите название деревни: ");
				rewind(stdin);
				scanf_s("%s", ptr[i].addr.d.village, MAX + 1);
			}

			printf("Введите номер дома - ");
			scanf_s("%s", ptr[i].addr.d.house, MAX + 1);
			while (strlen(ptr[i].addr.d.house) == 0)                  // проверка на пустую строку
			{
				printf("Ошибка! Номер дома не может быть пустым. Введите номер дома: ");
				rewind(stdin);
				scanf_s("%s", ptr[i].addr.d.house, MAX + 1);
			}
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
	while (var < 1 || var > 9)                                     // проверка выбора
	{
		printf("Ошибка! Введите число от 1 до 9: ");
		var = input_num();
	}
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
		filt_by_address_type(filt, MINSK);                                  // фильтр по Минску
		break;

	case 6:
		filt_by_address_type(filt, OBL_CENTR);                                  // фильтр по областным центрам
		break;

	case 7:
		filt_by_address_type(filt, OBL);                                  // фильтр по областям
		break;

	case 8:
		filt_by_address_type(filt, VILLAGE);                                  // фильтр по деревням
		break;

	case 9:
		clear_filt(filt, amount, ptr);                           // очистка фильтра
		break;
	}
	if_filt_free(filt);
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

void filt_by_address_type(student** filt, int type)                  // фильтр по месту проживания
{
	int temp = 0;
	for (int i = 0; filt[i] != NULL; i++)
	{
		if ((*filt[i]).address_type == type)                        // проверка типа адреса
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
void if_filt_free(student** filt)                              // если нет подходящих студентов 
{
	if (filt[0] == NULL)
	{
		printf("\nПодходящих студентов не найдено! Очистите фильтр для дальнейшей выборки!");
	}
	else 
	{
		output(filt);                                         // вывод отфильтрованных данных
	}
}
void input_stud_info(student* ptr, int i)
{
	printf("\nЗаполните информацию о %d студенте:", i + 1);
	printf("\nВведите имя студента - ");
	scanf_s("%s", ptr[i].name, MAX + 1);                       // ввод имени с ограничением длины
	while (strlen(ptr[i].name) == 0)                            // проверка на пустую строку
	{
		printf("Ошибка! Имя не может быть пустым. Введите имя: ");
		rewind(stdin);
		scanf_s("%s", ptr[i].name, MAX + 1);
	}

	printf("Введите фамилию студента - ");
	scanf_s("%s", ptr[i].surname, MAX + 1);                  // ввод фамилии
	while (strlen(ptr[i].surname) == 0)                      // проверка на пустую строку фамилии
	{
		printf("Ошибка! Фамилия не может быть пустой. Введите фамилию: ");
		rewind(stdin);
		scanf_s("%s", ptr[i].surname, MAX + 1);
	}
	printf("Введите возраст студента - ");
	scanf_s("%d", &ptr[i].age);                              // ввод возраста
	while (ptr[i].age < 16 || ptr[i].age > 100)              // проверка возраста
	{
		printf("Ошибка! Введите корректный возраст (16-100): ");
		rewind(stdin);
		scanf_s("%d", &ptr[i].age);
	}
	printf("Введите специальность студента - ");
	scanf_s("%s", ptr[i].spec, MAX + 1);                     // ввод специальности
	printf("Введите курс студента - ");
	scanf_s("%d", &ptr[i].kurs);                             // ввод курса
	while (ptr[i].kurs < 1 || ptr[i].kurs > 5)                 // проверка курса
	{
		printf("Ошибка! Введите номер курса (1-5): ");
		rewind(stdin);
		scanf_s("%d", &ptr[i].kurs);
	}
}
