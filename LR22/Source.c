#define _CRT_SECURE_NO_WARNINGS
#define _USE_MATH_DEFINES 
#include <locale.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

typedef double (*TFun)(double);

double Y(double x);
double V(double x);
double S(double x);

// задание 2
void print_table(TFun f, double xn, double xk, double h, const char* func_name);
void plot_graph(TFun f, double x0, double x1, const char* func_name);
double g_section_max(TFun f, double a, double b, double eps); // поиск максимума
void describe_function(TFun f, double a, double b, const char* func_name);
void write_to_file(TFun f, double x);
void read_from_file(TFun f);
void get_range(TFun f, double a, double b, const char* func_name);

// задание 3, вариант 18
int check_sign(TFun prtf, double xmin, double xmax);

void clear_input() 
{
    while (getchar() != '\n'); // очистка буфера
}

int main()
{
    setlocale(LC_ALL, "RUS");

    // задание 1

    TFun current_func = NULL; // указатель на математическую функцию
    const char* current_name = ""; // имя выбранной функции для вывода

    while (1)
    {
        printf("\n\n1. выбрать функцию Y(x)\n");
        printf("2. выбрать функцию V(x)\n");
        printf("3. выбрать функцию S(x)\n");
        printf("0. выход\n");
        printf("выберите функцию: ");

        int choice;
        if (scanf("%d", &choice) != 1) 
        { 
            clear_input(); 
            continue;
        }

        if (choice == 0)
        {
            break;
        }

        if (choice == 1) 
        { 
            current_func = Y;
            current_name = "Y(x)";
        }

        else if (choice == 2) 
        { 
            current_func = V;
            current_name = "V(x)";
        }

        else if (choice == 3)
        { 
            current_func = S; 
            current_name = "S(x)"; 
        }

        else
        { 
            printf("неверный выбор.\n"); 
            continue;
        }

        while (1)
        {
            printf("\n1. вычислить значение в точке\n");
            printf("2. табулировать на интервале\n");
            printf("3. операции с файлами (запись/чтение)\n");
            printf("4. построить график\n");
            printf("5. найти максимум\n");
            printf("6. описать функцию (монотонность, знак)\n");
            printf("7. вычислить размах по осям\n");
            printf("0. вернуться к выбору функции\n");
            printf("8. проверить функцию на знакопеременность\n");
            printf("выберите действие: ");

            int action;
            if (scanf("%d", &action) != 1)
            {
                clear_input(); 
                continue; 
            }

            if (action == 0)
            {
                break;
            }

            if (action == 1)
            {
                double x;
                printf("введите x: ");
                if (scanf("%lf", &x) != 1)
                {
                    clear_input(); 
                    continue;
                }

                double y = current_func(x);
                if (isnan(y))
                {
                    printf("x вне ОДЗ.\n");
                }

                else
                {
                    printf("%s(%lf) = %lf\n", current_name, x, y);
                }
            }

            else if (action == 2)
            {
                double a, b, h;
                printf("введите начало интервала (a): ");
                if (scanf("%lf", &a) != 1) 
                { 
                    clear_input();
                    continue;
                }

                printf("введите конец интервала (b): ");
                if (scanf("%lf", &b) != 1) 
                { 
                    clear_input();
                    continue;
                }

                printf("введите шаг (h): ");
                if (scanf("%lf", &h) != 1) 
                { 
                    clear_input(); 
                    continue; 
                }

                if (h <= 0 || a > b) 
                { 
                    printf("ошибка ввода интервала.\n");
                    continue; 
                }

                print_table(current_func, a, b, h, current_name);
            }

            else if (action == 3)
            {
                printf("1. записать x и f(x) в файл dat.txt\n");
                printf("2. считать x из файла и вычислить f(x)\n");
                int file_act;
                if (scanf("%d", &file_act) != 1) 
                { 
                    clear_input();
                    continue;
                }

                if (file_act == 1)
                {
                    double x;
                    printf("введите x для записи: ");
                    if (scanf("%lf", &x) != 1) 
                    { 
                        clear_input();
                        continue;
                    }

                    write_to_file(current_func, x);
                }

                else if (file_act == 2) 
                {
                    read_from_file(current_func);
                }
            }

            else if (action == 4)
            {
                double a, b;
                printf("введите начало и конец для графика: ");
                if (scanf("%lf %lf", &a, &b) != 2) 
                { 
                    clear_input();
                    continue;
                }

                plot_graph(current_func, a, b, current_name);
            }

            else if (action == 5)
            {
                double a, b, eps;
                printf("введите начало интервала (a): ");
                if (scanf("%lf", &a) != 1) 
                { 
                    clear_input();
                    continue;
                }

                printf("введите конец интервала (b): ");
                if (scanf("%lf", &b) != 1) 
                { 
                    clear_input();
                    continue; 
                }

                printf("введите точность (например 0.001): ");
                if (scanf("%lf", &eps) != 1) 
                { 
                    clear_input();
                    continue;
                }

                double max_x = g_section_max(current_func, a, b, eps);
                double max_y = current_func(max_x);
                if (isnan(max_y))
                {
                    printf("на интервале только ошибки ОДЗ.\n");
                }

                else
                {
                    printf("максимум: x = %lf, f(x) = %lf\n", max_x, max_y);
                }
            }

            else if (action == 6)
            {
                double a, b;
                printf("введите начало и конец интервала: ");
                if (scanf("%lf %lf", &a, &b) != 2)
                { 
                    clear_input(); 
                    continue; 
                }

                describe_function(current_func, a, b, current_name);
            }

            else if (action == 7)
            {
                double a, b;
                printf("введите начало и конец интервала: ");
                if (scanf("%lf %lf", &a, &b) != 2)
                { 
                    clear_input(); 
                    continue;
                }

                get_range(current_func, a, b, current_name);
            }

            else if (action == 8)
            {
                double a, b;
                printf("введите начало интервала (a): ");
                if (scanf("%lf", &a) != 1) 
                { 
                    clear_input(); 
                    continue;
                }

                printf("введите конец интервала (b): ");
                if (scanf("%lf", &b) != 1) 
                { 
                    clear_input(); 
                    continue; 
                }

                int res = check_sign(current_func, a, b);

                if (res == 1)
                {
                    printf("функция является знакопеременной.\n");
                }

                else if (res == 0)
                {
                    printf("функция является знакопостоянной.\n");
                }

                else
                {
                    printf("на данном интервале нет допустимых значений.\n");
                }

            }
        }
    }

    return 0;
}

double Y(double x)
{
    if (x <= 0)
    {
        return NAN; // обозначение ошибки
    }

    return log(fabs(sqrt(pow(x, 3))));
}

double V(double x)
{
    if (x > 1)
    {
        double tan_val = tan(x * x - 1);
        if (tan_val < 0)
        {
            return NAN;
        }

        return sqrt(tan_val);
    }

    else if (x >= 0 && x <= 1)
    {
        return -2.0 * x;
    }

    else
    {
        return exp(cos(x));
    }
}

double S(double x)
{

    if (x == -1.0)
    {
        return NAN; // ОДЗ не должно быть равно нулю
    }

    double t = (x - 1.0) / (x + 1.0);
    double t2 = t * t;
    double t3 = t2 * t;
    double t5 = t3 * t2;
    double t7 = t5 * t2;

    return t + (t3 / 3.0) + (t5 / 5.0) + (t7 / 7.0);
}

void print_table(TFun f, double xn, double xk, double h, const char* func_name)
{
    printf("--------------------------------------------------\n");
    printf("|       x       |             f(x)             |\n");
    printf("--------------------------------------------------\n");

    double eps = 0.000001;
    int steps = (int)floor((xk - xn) / h + eps);

    for (int i = 0; i <= steps; i++)
    {
        double x = xn + i * h;
        double y = f(x);

        if (isnan(y))
        {
            printf("| %13.4lf |         ОШИБКА             |\n", x);
        }

        else
        {
            printf("| %13.4lf | %28.6lf |\n", x, y);
        }
    }
}

void write_to_file(TFun f, double x)
{
    double y = f(x);
    FILE* file = fopen("dat.txt", "a");
    if (file)
    {
        if (isnan(y))
        {
            fprintf(file, "%lf, НЕТ_ЗНАЧЕНИЯ\n", x);
        }

        else
        {
            fprintf(file, "%lf, %lf\n", x, y);
        }

        fclose(file);

        printf("данные записаны в dat.txt\n");
    }

    else
    {
        printf("ошибка открытия файла!\n");
    }
}

void read_from_file(TFun f)
{
    FILE* file = fopen("dat.txt", "r"); // "r" - только чтение
    if (file)
    {
        char line[100];
        printf("результаты из файла:\n");
        while (fgets(line, sizeof(line), file))
        {
            double x;
            if (sscanf(line, "%lf", &x) == 1)
            {
                double y = f(x);
                if (isnan(y))
                {
                    printf("x = %lf | ОШИБКА\n", x);
                }

                else
                {
                    printf("x = %lf | f(x) = %lf\n", x, y);
                }
            }
        }

        fclose(file);
    }

    else
    {
        printf("файл dat.txt не найден или пуст!\n");
    }
}

void plot_graph(TFun f, double x0, double x1, const char* func_name)
{
    int SCREENW = 60; // ширина графика в символах
    int SCREENH = 20; // высота графика в символах

    double ymin = 1e9, ymax = -1e9;
    double hx = (x1 - x0) / (SCREENW - 1);

    for (int i = 0; i < SCREENW; i++)
    {
        double x = x0 + i * hx;
        double y = f(x);

        if (!isnan(y))
        {
            if (y < ymin)
            {
                ymin = y;
            }

            if (y > ymax)
            {
                ymax = y;
            }
        }
    }

    if (ymax == ymin)
    {
        ymax = ymin + 1.0; // защита от деления на ноль
    }

    double hy = (ymax - ymin) / (SCREENH - 1);
    int yz = (int)floor((ymax - 0.0) / hy);
    int xz = (int)floor((0.0 - x0) / hx);

    printf("\nграфик %s на [%.2lf; %.2lf]\n", func_name, x0, x1);

    for (int r = 0; r < SCREENH; r++)
    {
        for (int c = 0; c < SCREENW; c++)
        {
            double x = x0 + c * hx;
            double y = f(x);

            int target_r = -1;
            if (!isnan(y))
            {
                target_r = (int)floor((ymax - y) / hy);
            }

            if (r == target_r)
            {
                putchar('*'); // если сюда попадает график функции - ставим звездочку
            }

            else if (r == yz && c == xz)
            {
                putchar('+'); // пересечение осей
            }

            else if (r == yz)
            {
                putchar('-'); // горизонтальная ось X
            }

            else if (c == xz)
            {
                putchar('|'); // вертикальная ось Y
            }

            else
            {
                putchar(' '); // пустое место
            }
        }

        putchar('\n');
    }
}

double g_section_max(TFun f, double a, double b, double eps)
{
    double phi = (1.0 + sqrt(5.0)) / 2.0;
    double resphi = 2.0 - phi;
    double x1 = a + resphi * (b - a);
    double x2 = b - resphi * (b - a);
    double f1 = f(x1);
    double f2 = f(x2);

    while (fabs(b - a) > eps)
    {
        if (f1 > f2)
        {
            b = x2; x2 = x1; f2 = f1;
            x1 = a + resphi * (b - a);
            f1 = f(x1);
        }

        else
        {
            a = x1; x1 = x2; f1 = f2;
            x2 = b - resphi * (b - a);
            f2 = f(x2);
        }
    }

    return (a + b) / 2.0;
}

void describe_function(TFun f, double a, double b, const char* func_name)
{
    double h = (b - a) / 100.0;
    int increasing = 1, decreasing = 1;
    int has_positive = 0, has_negative = 0;
    double prev_y = f(a);

    for (double x = a + h; x <= b; x += h)
    {
        double y = f(x);
        if (!isnan(y) && !isnan(prev_y))
        {
            if (y < prev_y)
            {
                increasing = 0;
            }

            if (y > prev_y)
            {
                decreasing = 0;
            }

            if (y > 0)
            {
                has_positive = 1;
            }

            if (y < 0)
            {
                has_negative = 1;
            }
        }

        prev_y = y;
    }

    if (increasing)
    {
        printf("функция монотонно возрастает.\n");
    }

    else if (decreasing)
    {
        printf("функция монотонно убывает.\n");
    }

    else
    {
        printf("функция немонотонна.\n");
    }

    if (has_positive && has_negative)
    {
        printf("функция знакопеременна.\n");
    }

    else
    {
        printf("функция знакопостоянна.\n");
    }
}

void get_range(TFun f, double a, double b, const char* func_name)
{
    double h = (b - a) / 100.0;
    double ymin = 1e9, ymax = -1e9;
    int valid = 0;

    for (double x = a; x <= b; x += h)
    {
        double y = f(x);
        if (!isnan(y))
        {
            if (y < ymin)
            {
                ymin = y;
            }

            if (y > ymax)
            {
                ymax = y;
            }

            valid = 1;
        }
    }

    printf("размах по оси X: %.4lf\n", b - a);
    if (valid)
    {
        printf("размах по оси Y: %.6lf (от %.6lf до %.6lf)\n", ymax - ymin, ymin, ymax);
    }

    else
    {
        printf("на данном интервале нет допустимых значений.\n");
    }
}

// задание 3, вариант 18

int check_sign(TFun prtf, double xmin, double xmax)
{
    int has_positive = 0; // нашли положительное значение
    int has_negative = 0; // нашли отрицательное значение
    int valid_points = 0; // счетчик точек, где функция существует

    int steps = 1000;
    double h = (xmax - xmin) / steps;

    for (int i = 0; i <= steps; i++)
    {
        double x = xmin + i * h;
        double y = prtf(x);

        if (!isnan(y))
        {
            valid_points++;

            if (y > 0)
            {
                has_positive = 1;
            }

            if (y < 0)
            {
                has_negative = 1;
            }

            if (has_positive && has_negative)
            {
                return 1;
            }
        }
    }

    if (valid_points == 0)
    {
        return -1;
    }

    return 0;
}