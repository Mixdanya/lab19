#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>

typedef struct kinoseans
{
    char title[64];
    char hall[32];
    int hour;
    int minute;
    float price;
} Kinoseans;

double calc_func(double x);
int write_kinoseans(const char* filename, Kinoseans* arr, int n);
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

int write_kinoseans(const char* filename, Kinoseans* arr, int n)
{
    FILE* out = fopen(filename, "w");
    int i;
    if (out == NULL) return 0;
    for (i = 0; i < n; i++)
    {
        fprintf(out, "%s %s %02d %02d %.2f\n",
            arr[i].title, arr[i].hall, arr[i].hour, arr[i].minute, arr[i].price);
    }
    fclose(out);
    return 1;
}

int task3()
{
    Kinoseans arr[3] = {
        { "Домик_в_лесу", "Зал_1", 18, 30, 350.0f },
        { "Зимняя_сказка", "Зал_2", 20, 15, 420.0f },
        { "Космос", "Зал_3", 21, 45, 500.0f }
    };
    printf("\nЗадание 3 (ДЗ)\n");
    if (write_kinoseans("kinoseans.txt", arr, 3))
        printf("Структуры записаны в файл kinoseans.txt.\n");
    else
        printf("Ошибка записи в файл kinoseans.txt.\n");
    return 0;
}
