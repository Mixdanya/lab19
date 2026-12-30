#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>

typedef struct motorcycle
{
    char brand[64];
    int year;
    char reg_date[16];
    float power;
    int damaged;
} Motorcycle;

double calc_func(double x);
int write_motorcycles(const char* filename, Motorcycle* arr, int n);
int task1();
int task2();
int task3();

int main()
{
    setlocale(LC_ALL, "ru_RU.UTF-8");
    task1();
    task2();
    task3();
    return 0;
}

double calc_func(double x)
{
    return x * x - pow(cos(x + 1.0), 2.0);
}

int task1()
{
    FILE* out;
    printf("\nЗадание 1\n");
    out = fopen("number.txt", "w");
    if (out == NULL)
    {
        printf("Ошибка открытия файла number.txt\n");
        return 0;
    }
    fprintf(out, "%d\n", 5);
    fclose(out);

    out = fopen("number.txt", "a");
    if (out == NULL)
    {
        printf("Ошибка дозаписи в файл number.txt\n");
        return 0;
    }
    fprintf(out, "%.2f\n", 12.56f);
    fclose(out);
    printf("Файл number.txt успешно создан и дополнен.\n");
    return 0;
}

int task2()
{
    FILE* out;
    double a, b, h, x, y;
    int mode;
    printf("\nЗадание 2\n");
    printf("Введите начало интервала, конец интервала и шаг: ");
    if (scanf("%lf %lf %lf", &a, &b, &h) != 3 || a > b || h <= 0.0)
    {
        printf("Неверные параметры интервала.\n");
        return 0;
    }
    printf("Выберите режим (1 - новый файл, 2 - дозапись): ");
    if (scanf("%d", &mode) != 1) return 0;

    out = fopen("temp.txt", (mode == 2) ? "a" : "w");
    if (out == NULL)
    {
        printf("Ошибка открытия файла temp.txt\n");
        return 0;
    }
    for (x = a; x <= b + 1e-9; x += h)
    {
        y = calc_func(x);
        fprintf(out, "%.4lf %.4lf\n", x, y);
    }
    fclose(out);
    printf("Результаты табулирования записаны в temp.txt.\n");
    return 0;
}

int write_motorcycles(const char* filename, Motorcycle* arr, int n)
{
    FILE* out = fopen(filename, "w");
    int i;
    if (out == NULL) return 0;
    for (i = 0; i < n; i++)
    {
        fprintf(out, "%s %d %s %.1f %d\n",
            arr[i].brand, arr[i].year, arr[i].reg_date, arr[i].power, arr[i].damaged);
    }
    fclose(out);
    return 1;
}

int task3()
{
    Motorcycle arr[4] = {
        { "Yamaha_R1", 2020, "12.04.2021", 200.0f, 1 },
        { "Honda_CBR600", 2018, "05.06.2019", 118.0f, 0 },
        { "Kawasaki_Ninja", 2022, "20.03.2022", 150.0f, 1 },
        { "Ducati_Panigale", 2021, "11.08.2021", 214.0f, 1 }
    };
    printf("\nЗадание 3 (ДЗ, вариант 20: запись Мотоцикл)\n");
    if (write_motorcycles("motorcycles.txt", arr, 4))
        printf("Структуры записаны в файл motorcycles.txt.\n");
    else
        printf("Ошибка записи в файл motorcycles.txt.\n");
    return 0;
}
