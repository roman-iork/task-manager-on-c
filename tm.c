#include <stdio.h>
#include <stdlib.h>
#include <string.h> // Подключаем для использования strcmp()

// 1. Определяем структуру для задачи
typedef struct {
    int id;
    char description[200];
    int is_completed; // 0 - не выполнена, 1 - выполнена
} Task;

// Константа для имени файла, где хранятся задачи
#define TASKS_FILE "tasks.txt"


// Функция для вывода мануала.
// Вынесем её отдельно, чтобы main() был чище.
void print_manual() {
    printf("=== Менеджер задач (Task Manager) ===\n\n");
    printf("Это консольное приложение для управления вашим списком дел.\n\n");
    printf("Доступные команды:\n");
    printf("  ./tm man         - Показать этот мануал по использованию.\n");
    printf("  ./tm add         - Добавить новую задачу в список.\n"); // План на будущее
    printf("  ./tm list        - Вывести список всех задач.\n");     // План на будущее
    printf("  ./tm done [ID]   - Пометить задачу с номером [ID] как выполненную.\n"); // План на будущее
    printf("  ./tm delete [ID] - Удалить задачу с номером [ID].\n"); // План на будущее
    printf("\nПриятного использования!\n");
}

// Функция для добавления новой задачи
void add_task() {
    char new_description[200];
    int new_id = 1; // Начальный ID для новой задачи

    // --- Шаг 1: Определяем новый ID ---
    FILE *file = fopen(TASKS_FILE, "r"); // Пробуем открыть файл для чтения
    if (file != NULL) {
        // Если файл существует, найдем максимальный ID в нем
        Task temp_task;
        while (fscanf(file, "%d,%[^,],%d\n", &temp_task.id, temp_task.description, &temp_task.is_completed) == 3) {
            if (temp_task.id >= new_id) {
                new_id = temp_task.id + 1;
            }
        }
        fclose(file);
    }

    // --- Шаг 2: Запрашиваем описание у пользователя ---
    printf("Введите описание новой задачи: ");
    // fgets безопаснее scanf для строк, так как не допустит переполнения буфера
    if (fgets(new_description, sizeof(new_description), stdin) != NULL) {
        // Удаляем символ переноса строки, если он есть
        new_description[strcspn(new_description, "\n")] = '\0';

        // --- Шаг 3: Записываем новую задачу в файл ---
        file = fopen(TASKS_FILE, "a"); // "a" означает append (добавить в конец)
        if (file != NULL) {
            fprintf(file, "%d,%s,0\n", new_id, new_description);
            fclose(file);
            printf("Задача успешно добавлена с ID %d!\n", new_id);
        } else {
            printf("Ошибка: не удалось записать задачу в файл.\n");
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc == 2) {
        if (strcmp(argv[1], "man") == 0) {
            print_manual();
        } else if (strcmp(argv[1], "add") == 0) {
            add_task();
        } else if (strcmp(argv[1], "list") == 0) {
            printf("Функционал вывода списка задач еще не реализован. Используйте './tm add' для добавления.\n");
        } else {
            printf("Неизвестная команда '%s'. Введите './tm man' для справки.\n", argv[1]);
        }
    } else {
        printf("Краткая помощь: введите './tm man' для получения полного руководства.\n");
    }

    return 0;
}