#include "stack.h"
#include "err.h"
#include "sort.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

bool input(int* n, int min, int max) {
    while (true) {
        long long int long_n;
        char ch = 0;

        int scan = scanf("%lld%c", &long_n, &ch);

        if (scan == -1) {
            clearerr(stdin);
            printf("\nпопробуйте другой ввод: ");
            continue;
        }

        if (scan == 2 && ch == '\n') {
            if (long_n >= min && long_n <= max) {
                *n = (int)long_n;
                return true;
            }
            printf("вводите числа от %d до %d: ", min, max);
            continue;
        }

        if (scan == 0) {
            char exit_ch = 0;
            char check_enter = 0;

            int res = scanf(" %c%c", &exit_ch, &check_enter);

            if (res >= 1 && (exit_ch == 'e' || exit_ch == 'E')) {
                if (res == 1 || check_enter == '\n') {
                    return false;
                }
            }
        }

        scanf("%*[^\n]");
        scanf("%*c");
        printf("\nпопробуйте другой ввод: ");
    }
}

Err read_from_file(const char* filename, Stack* stack) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        return ERR_ARGUMENT;
    }

    int value = 0;
    while (fscanf(file, "%d", &value) == 1) {
        Err err = push(stack, value);
        if (err != ERR_OK) {
            fclose(file);
            return err;
        }
    }

    if (!feof(file)) {
        fclose(file);
        return ERR_ARGUMENT;
    }

    fclose(file);
    return ERR_OK;
}  

Err read_from_console(Stack* stack) {
    printf("Введите числа через пробел (для завершения введите 'e'): ");
    while (true) {
        int value = 0;
        int scan = scanf("%d", &value);

        if (scan == 1) {
            Err err = push(stack, value);
            if (err != ERR_OK) {
                return err;
            }
            continue;
        }

        if (scan == EOF) {
            return ERR_EOF;
        }

        char exit_ch = 0;
        if (scanf(" %c", &exit_ch) == 1 && (exit_ch == 'e' || exit_ch == 'е')) {
            scanf("%*[^\n]");
            scanf("%*c");
            break;
        }

        scanf("%*[^\n]");
        scanf("%*c");
        printf("Ошибка ввода. Продолжите ввод чисел или введите 'e': ");
    }
    return ERR_OK;
}

void menu() {
    printf("\n==================================MENU====================================\n");
    printf("выберите алгоритм сортировки:\n");
    printf(" 1 - Сортировка методом прямого включения\n");
    printf(" 2 - Сортировка слиянием\n");
    printf("==========================================================================\n");
    printf("Ваш выбор: ");
}

int main(int argc, char** argv) {
    Stack stack;
    Err err = create_stack(&stack);
    if (err != ERR_OK) {
        printf("Ошибка инициализации стека\n");
        return 1;
    }

    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        err = read_from_file(argv[2], &stack);
        if (err != ERR_OK) {
            printf("Ошибка чтения данных из файла '%s'\n", argv[2]);
            free_stack(&stack);
            return 1;
        }
    } else if (argc == 1) {
        err = read_from_console(&stack);
        if (err != ERR_OK) {
            printf("Ошибка чтения данных с клавиатуры\n");
            free_stack(&stack);
            return 1;
        }
    } else {
        printf("Неправильные аргументы. Образец: %s [--file <filename>]\n", argv[0]);
        free_stack(&stack);
        return 1;
    }

    if (stack.size == 0) {
        printf("Стек пуст, сортировать нечего.\n");
        free_stack(&stack);
        return 0;
    }

    printf("\nИсходный стек (%d элементов):\n", stack.size);
    print_stack(&stack);

    menu();
    int sort_type = 0;
    if (!input(&sort_type, 1, 2)) {
        printf("Ввод отменен\n");
        free_stack(&stack);
        return 1;
    }

    clock_t start = 0;
    clock_t end = 0;

    if (sort_type == 1) {
        start = clock();
        err = stack_sort_insertion(&stack);
        end = clock();
    } else if (sort_type == 2) {
        start = clock();
        err = stack_sort_merge(&stack);
        end = clock();
    }

    if (err != ERR_OK) {
        printf("Ошибка во время сортировки (код %d)\n", err);
        free_stack(&stack);
        return 1;
    }

    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

    printf("\nОтсортированный стек (%d элементов):\n", stack.size);
    print_stack(&stack);
    printf("Время выполнения сортировки: %.6f сек.\n", time_spent);

    free_stack(&stack);
    return 0;
}