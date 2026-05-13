#include "L11.h"
#include <cctype>
#include <cstring>
#include <stdlib.h>

// Валидация логина
bool validate_login(const char* login) {
    if (strlen(login) > MAX_LOGIN_LENGTH) return false;
    for (int i = 0; login[i]; i++) {
        if (!isalnum(login[i])) return false;
    }
    return true;
}

// Валидация PIN-кода

// Поправить правую границу так, чтобы было огран на кол во символов (типа <= 9999 или <10000)
bool validate_pin(int pin) {
    return pin >= 0 && pin <= 100000;
}

// Регистрация нового пользователя
ErrorCode register_user(User* users, int* user_count) {
    if (*user_count >= MAX_USERS) {
        printf("%s\n", error_messages[ERROR_COMMAND_LIMIT_EXCEEDED]);
        return ERROR_COMMAND_LIMIT_EXCEEDED;
    }

    User new_user;
    printf("Введите логин (до 6 символов, только буквы и цифры): ");
    if (scanf("%6s", new_user.login) != 1) {
        printf("Ошибка ввода логина.\n");
        return ERROR_INVALID_LOGIN;
    }

    if (!validate_login(new_user.login)) {
        printf("%s\n", error_messages[ERROR_INVALID_LOGIN]);
        return ERROR_INVALID_LOGIN;
    }

    // Проверка на уникальность логина 

    // Есть смысл внести это в валидацию логина
    for (int i = 0; i < *user_count; i++) {
        if (strcmp(users[i].login, new_user.login) == 0) {
            printf("%s\n", error_messages[ERROR_LOGIN_EXISTS]);
            return ERROR_LOGIN_EXISTS;
        }
    }

    printf("Введите PIN (0-100000): ");
    if (scanf("%d", &new_user.pin) != 1) {
        printf("Ошибка ввода PIN.\n");
        return ERROR_INVALID_PIN;
    }

    if (!validate_pin(new_user.pin)) {
        printf("%s\n", error_messages[ERROR_INVALID_PIN]);
        return ERROR_INVALID_PIN;
    }

    new_user.sanctions = -1; // -1 означает отсутствие санкций
    users[(*user_count)++] = new_user;
    printf("Пользователь успешно зарегистрирован.\n");
    return SUCCESS;
}

// Аутентификация пользователя
User* authenticate_user(const User* users, int user_count) {
    char login[MAX_LOGIN_LENGTH + 1];
    int pin;

    printf("Логин: ");
    if (scanf("%6s", login) != 1) {
        printf("Ошибка ввода логина.\n");
        return NULL;
    }

    printf("PIN: ");
    if (scanf("%d", &pin) != 1) {
        printf("Ошибка ввода PIN.\n");
        return NULL;
    }

    for (int i = 0; i < user_count; i++) {
        if (strcmp(users[i].login, login) == 0 && users[i].pin == pin) {
            return (User*)&users[i];
        }
    }

    return NULL;
}

// Вывод текущего времени
ErrorCode print_time() {
    time_t now = time(NULL);
    if (now == -1) {
        printf("%s\n", error_messages[ERROR_TIME]);
        return ERROR_TIME;
    }
    struct tm* tm = localtime(&now);
    if (!tm) {
        printf("%s\n", error_messages[ERROR_TIME]);
        return ERROR_TIME;
    }
    printf("Текущее время: %02d:%02d:%02d\n", tm->tm_hour, tm->tm_min, tm->tm_sec);
    return SUCCESS;
}

// Вывод текущей даты
ErrorCode print_date() {
    time_t now = time(NULL);
    if (now == -1) {
        printf("%s\n", error_messages[ERROR_DATE]);
        return ERROR_DATE;
    }
    struct tm* tm = localtime(&now);
    if (!tm) {
        printf("%s\n", error_messages[ERROR_DATE]);
        return ERROR_DATE;
    }
    printf("Текущая дата: %02d:%02d:%04d\n", tm->tm_mday, tm->tm_mon + 1, tm->tm_year + 1900);
    return SUCCESS;
}

// Вычисление прошедшего времени
ErrorCode howmuch(time_t start_time, char flag) {
    time_t now = time(NULL);
    if (now == -1) {
        printf("%s\n", error_messages[ERROR_TIME]);
        return ERROR_TIME;
    }
    double diff = difftime(now, start_time);

    // Массив конверсий
    TimeConversion conversions[] = {
            {'s', 1.0, "Секунд прошло"},
            {'m', 60.0, "Минут прошло"},
            {'h', 3600.0, "Часов прошло"},
            {'y', 3600.0 * 24 * 365, "Лет прошло"}
    };

    bool found = false;
    for (size_t i = 0; i < ARRAY_SIZE(conversions); i++) {
        if (conversions[i].flag == flag) {
            printf("%s: %.2f\n", conversions[i].unit, diff / conversions[i].multiplier);
            found = true;
            break;
        }
    }

    if (!found) {
        printf("%s\n", error_messages[ERROR_INVALID_FLAG]);
        return ERROR_INVALID_FLAG;
    }
    return SUCCESS;
}

Валерия Болдинова, [19.03.2025 2:23]


// Установка санкций
ErrorCode sanctions(User* users, int user_count, char* username, int number, const char* filename) {
    int confirm;
    printf("Введите 12345 для подтверждения санкций: ");
    if (scanf("%d", &confirm) != 1) {
        printf("Ошибка ввода подтверждения.\n");
        return ERROR_SANCTIONS_NOT_CONFIRMED;
    }

    if (confirm != 12345) {
        printf("%s\n", error_messages[ERROR_SANCTIONS_NOT_CONFIRMED]);
        return ERROR_SANCTIONS_NOT_CONFIRMED;
    }

    for (int i = 0; i < user_count; i++) {
        if (strcmp(users[i].login, username) == 0) {
            users[i].sanctions = number;
            printf("Санкции применены к %s.\n", username);

            // Сохраняем изменения в файл
            save_users(users, user_count, filename);
            return SUCCESS;
        }
    }

    printf("%s\n", error_messages[ERROR_USER_NOT_FOUND]);
    return ERROR_USER_NOT_FOUND;
}

// Обработчик команды Time
int handle_time(char** args, User* current_user, User* users, int user_count, time_t session_start, int* command_count, const char* filename) {
    ErrorCode result = print_time();
    if (result != SUCCESS) {
        printf("%s\n", error_messages[result]);
    }
    return 1;
}

// Обработчик команды Date
int handle_date(char** args, User* current_user, User* users, int user_count, time_t session_start, int* command_count, const char* filename) {
    ErrorCode result = print_date();
    if (result != SUCCESS) {
        printf("%s\n", error_messages[result]);
    }
    return 1;
}

// Обработчик команды Howmuch
int handle_howmuch(char** args, User* current_user, User* users, int user_count, time_t session_start, int* command_count, const char* filename) {
    if (args[1] && args[2]) {
        char flag = args[2][0];
        ErrorCode result = howmuch(session_start, flag);
        if (result != SUCCESS) {
            printf("%s\n", error_messages[result]);
        }
    } else {
        printf("Использование: Howmuch <время> флаг\n");
    }
    return 1;
}

// Обработчик команды Sanctions
int handle_sanctions(char** args, User* current_user, User* users, int user_count, time_t session_start, int* command_count, const char* filename) {
    if (args[1] && args[2]) {
        int number = atoi(args[2]);
        ErrorCode result = sanctions(users, user_count, args[1], number, filename);
        if (result != SUCCESS) {
            printf("%s\n", error_messages[result]);
        }
    } else {
        printf("Использование: Sanctions логин <число>\n");
    }
    return 1;
}

// Обработчик команды Logout
int handle_logout(char** args, User* current_user, User* users, int user_count, time_t session_start, int* command_count, const char* filename) {
    printf("Выход из системы...\n");
    return 0;
}

// Обработчик команды Exit
int handle_exit(char** args, User* current_user, User* users, int user_count, time_t session_start, int* command_count, const char* filename) {
    printf("Выход из приложения...\n");
    return 0;
}

// Массив команд
Command commands[] = {
        {"Time", handle_time},
        {"Date", handle_date},
        {"Howmuch", handle_howmuch},
        {"Sanctions", handle_sanctions},
        {"Logout", handle_logout},
        {"Exit", handle_exit}
};

// Функция для выполнения команды
int execute_command(char** args, User* current_user, User* users, int user_count, time_t session_start, int* command_count, const char* filename) {
    if (args[0] == NULL) {
        return 1; // Пустая команда
    }

    // Проверка санкций
    if (current_user->sanctions == 0) {
        printf("%s\n", error_messages[ERROR_COMMAND_LIMIT_EXCEEDED]);
        return 1;
    }

    // Поиск команды в массиве
    for (size_t i = 0; i < ARRAY_SIZE(commands); i++) {
        if (strcmp(args[0], commands[i].name) == 0) {
            int result = commands[i].handler(args, current_user, users, user_count, session_start, command_count, filename);

Валерия Болдинова, [19.03.2025 2:23]


            // Уменьшаем санкции на 1 после выполнения команды
            if (current_user->sanctions > 0) {
                current_user->sanctions--;
                save_users(users, user_count, filename); // Сохраняем изменения в файл
            }

            return result;
        }
    }

    // Если команда не найдена
    printf("%s\n", error_messages[ERROR_INVALID_COMMAND]);
    return 1;
}

// Основной цикл оболочки
void lsh_loop(User* current_user, User* users, int user_count, const char* filename) {
    char line[MAX_LINE_LENGTH];
    int status = 1;
    time_t session_start = time(NULL);
    int command_count = 0;

    const char* welcome_message = "Добро пожаловать, %s! Вот что я умею:\n"
                                  "Time - текущее время\n"
                                  "Date - текущая дата\n"
                                  "Howmuch <time> flag - прошедшее время\n"
                                  "Sanctions username <number> - установить санкции\n"
                                  "Logout - выйти из системы\n"
                                  "Exit - выйти из приложения\n";
    printf(welcome_message, current_user->login);

    while (status) {
        printf("> ");
        if (!fgets(line, MAX_LINE_LENGTH, stdin)) {
            break;
        }

        // Удаление символа новой строки
        line[strcspn(line, "\n")] = 0;

        // Разделение строки на аргументы
        char* args[MAX_ARGS];
        args[0] = strtok(line, " ");
        for (int i = 1; i < MAX_ARGS; i++) {
            args[i] = strtok(NULL, " ");
        }

        // Выполнение команды
        status = execute_command(args, current_user, users, user_count, session_start, &command_count, filename);
    }
}

void load_users(User* users, int* user_count, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Файл %s не найден. Будет создан новый.\n", filename);
        return;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)) {
        char login[MAX_LOGIN_LENGTH + 1];
        int pin, sanctions;

        // Разбиваем строку на логин, пин и санкции
        if (sscanf(line, "%6[^:]:%d:%d", login, &pin, &sanctions) == 3) {
            strcpy(users[*user_count].login, login);
            users[*user_count].pin = pin;
            users[*user_count].sanctions = sanctions;
            (*user_count)++;
        }
    }

    fclose(file);
}

void save_users(User* users, int user_count, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        printf("Ошибка при открытии файла %s для записи.\n", filename);
        return;
    }

    for (int i = 0; i < user_count; i++) {
        fprintf(file, "%s:%d:%d\n", users[i].login, users[i].pin, users[i].sanctions);
    }

    fclose(file);
}

int main(int argc, char* argv[]) {
    // Проверка, что имя файла передано как аргумент
    if (argc != 2) {
        printf("Использование: %s <имя_файла>\n", argv[0]);
        return 1;
    }

    const char* filename = argv[1]; // Имя файла из аргумента
    User users[MAX_USERS];
    int user_count = 0;

    // Загрузка пользователей из файла
    load_users(users, &user_count, filename);

    while (1) {
        printf("1. Регистрация\n2. Логин\n0. Выход\n");
        int choice;
        if (scanf("%d", &choice) != 1) {
            printf("Ошибка ввода выбора.\n");
            while (getchar() != '\n'); // Очистка буфера ввода
            continue;
        }

Валерия Болдинова, [19.03.2025 2:23]


        if (choice == 1) {
            ErrorCode result = register_user(users, &user_count);
            if (result != SUCCESS) {
                printf("%s\n", error_messages[result]);
            } else {
                // Сохраняем пользователей после регистрации
                save_users(users, user_count, filename);
            }
        } else if (choice == 2) {
            User* current_user = authenticate_user(users, user_count);
            if (current_user) {
                printf("Аутентификация успешна.\n");
                lsh_loop(current_user, users, user_count, filename);
            } else {
                printf("%s\n", error_messages[ERROR_USER_NOT_FOUND]);
            }
        } else if (choice == 0) {
            // Сохраняем пользователей перед выходом
            save_users(users, user_count, filename);
            printf("Выход из приложения...\n");
            break;
        } else {
            printf("%s\n", error_messages[ERROR_INVALID_COMMAND]);
        }
    }

    return 0;
}