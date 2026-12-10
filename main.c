/*
 * APL121 - Бие даалт №2: Мини төсөл
 * Сэдэв: Оюутны дүнгийн систем (Голч дүн - GPA)
 * Оюутны ID, нэр, хичээлүүдийн оноо/кредитийг хадгалж,
 * голч дүн бодох, хайх, эрэмбэлэх, дүнгийн хуудас хэвлэх консол программ.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define MAX_COURSES  6
#define DATA_FILE    "data/students.txt"

struct Course {
    char   name[30];
    int    credit;
    double score;
};

struct Student {
    char          id[12];
    char          name[40];
    int           courseCount;
    struct Course courses[MAX_COURSES];
    double        gpa;
};

/* ---- Прототипууд ---- */
void   showMenu(void);
void   readLine(const char *prompt, char *buf, int size);
int    readInt(const char *prompt, int min, int max);
double readDouble(const char *prompt, double min, double max);
double gradePoint(double score);
int    creditSum(const struct Course *c, int n);          /* рекурсив */
double weightedSum(const struct Course *c, int n);        /* рекурсив */
void   calcGPA(struct Student *s);                        /* заагчаар дамжуулна */
int    loadStudents(struct Student *arr, int *count);
int    saveStudents(const struct Student *arr, int count);
void   addStudent(struct Student *arr, int *count);
void   printAll(const struct Student *arr, int count);
int    findById(const struct Student *arr, int count, const char *id);
void   searchByName(const struct Student *arr, int count);
void   sortByGpa(struct Student *arr, int count);
void   printTranscript(const struct Student *s);

int main(void)
{
    struct Student students[MAX_STUDENTS];
    int count = 0, choice, idx;
    char id[12];

    if (loadStudents(students, &count))
        printf("Файлаас %d оюутан уншлаа.\n", count);
    else
        printf("Өгөгдлийн файл олдсонгүй. Шинээр эхэллээ.\n");
    do {
        showMenu();
        choice = readInt("Сонголт: ", 0, 6);
        switch (choice) {
            case 1: addStudent(students, &count); break;
            case 2: printAll(students, count); break;
            case 3:
                readLine("Хайх ID: ", id, sizeof id);
                idx = findById(students, count, id);
                if (idx >= 0) printTranscript(&students[idx]);
                else printf("ID олдсонгүй.\n");
                break;
            case 4: searchByName(students, count); break;
            case 5: sortByGpa(students, count); printAll(students, count); break;
            case 6:
                readLine("Дүнгийн хуудасны ID: ", id, sizeof id);
                idx = findById(students, count, id);
                if (idx >= 0) printTranscript(&students[idx]);
                else printf("ID олдсонгүй.\n");
                break;
            case 0: printf("Өгөгдлийг хадгалж байна...\n"); break;
        }
    } while (choice != 0);
    if (!saveStudents(students, count))
        printf("Анхааруулга: файлд хадгалж чадсангүй!\n");
    return 0;
}

void showMenu(void)
{
    printf("\n===== ОЮУТНЫ ДҮНГИЙН СИСТЕМ =====\n");
    printf("1. Оюутан нэмэх\n");
    printf("2. Бүх оюутныг харах\n");
    printf("3. ID-аар хайх\n");
    printf("4. Нэрээр хайх\n");
    printf("5. Голч дүнгээр эрэмбэлэх (буурахаар)\n");
    printf("6. Дүнгийн хуудас хэвлэх\n");
    printf("0. Гарах\n");
}

/* Мөр уншина. Хоосон байвал дахин асууна. */
void readLine(const char *prompt, char *buf, int size)
{
    char tmp[256];
    int ok = 0;
    while (!ok) {
        printf("%s", prompt);
        if (fgets(tmp, sizeof tmp, stdin) == NULL) {
            printf("\nОролт дууслаа.\n");
            exit(0);
        }
        tmp[strcspn(tmp, "\r\n")] = '\0';
        if (strlen(tmp) == 0)
            printf("Хоосон байж болохгүй.\n");
        else if (strchr(tmp, ';') != NULL)
            printf("';' тэмдэгт хэрэглэж болохгүй.\n");
        else if ((int)strlen(tmp) >= size)
            printf("Хэт урт байна (дээд тал нь %d тэмдэгт).\n", size - 1);
        else
            ok = 1;
    }
    strcpy(buf, tmp);
}

/* Бүхэл тоо уншина, [min,max] хязгаарт байхыг шалгана. */
int readInt(const char *prompt, int min, int max)
{
    char tmp[64], *end;
    long v;
    while (1) {
        printf("%s", prompt);
        if (fgets(tmp, sizeof tmp, stdin) == NULL) {
            printf("\nОролт дууслаа.\n");
            exit(0);
        }
        v = strtol(tmp, &end, 10);
        if (end == tmp || (*end != '\n' && *end != '\0'))
            printf("Буруу оролт. Бүхэл тоо оруулна уу.\n");
        else if (v < min || v > max)
            printf("%d-%d хооронд оруулна уу.\n", min, max);
        else
            return (int)v;
    }
}

double readDouble(const char *prompt, double min, double max)
{
    char tmp[64], *end;
    double v;
    while (1) {
        printf("%s", prompt);
        if (fgets(tmp, sizeof tmp, stdin) == NULL) {
            printf("\nОролт дууслаа.\n");
            exit(0);
        }
        v = strtod(tmp, &end);
        if (end == tmp || (*end != '\n' && *end != '\0'))
            printf("Буруу оролт. Тоо оруулна уу.\n");
        else if (v < min || v > max)
            printf("%.0f-%.0f хооронд оруулна уу.\n", min, max);
        else
            return v;
    }
}

/* Оноог 4 онооны системд хөрвүүлнэ (хялбаршуулсан хуваарь). */
double gradePoint(double score)
{
    if (score >= 90) return 4.0;
    if (score >= 80) return 3.0;
    if (score >= 70) return 2.0;
    if (score >= 60) return 1.0;
    return 0.0;
}

/* Рекурсив: нийт кредит */
int creditSum(const struct Course *c, int n)
{
    if (n == 0) return 0;
    return c[n - 1].credit + creditSum(c, n - 1);
}

/* Рекурсив: кредит x дүнгийн оноо-н нийлбэр */
double weightedSum(const struct Course *c, int n)
{
    if (n == 0) return 0.0;
    return c[n - 1].credit * gradePoint(c[n - 1].score) + weightedSum(c, n - 1);
}

void calcGPA(struct Student *s)
{
    int cr = creditSum(s->courses, s->courseCount);
    s->gpa = (cr > 0) ? weightedSum(s->courses, s->courseCount) / cr : 0.0;
}

/* Файлаас унших. Файл байхгүй бол 0 буцаана. */
int loadStudents(struct Student *arr, int *count)
{
    FILE *f = fopen(DATA_FILE, "r");
    struct Student *s;
    int i, ok;

    *count = 0;
    if (f == NULL) return 0;
    while (*count < MAX_STUDENTS) {
        s = &arr[*count];
        if (fscanf(f, " %11[^;];%39[^;];%d", s->id, s->name, &s->courseCount) != 3)
            break;
        if (s->courseCount < 1 || s->courseCount > MAX_COURSES) break;
        ok = 1;
        for (i = 0; i < s->courseCount && ok; i++) {
            if (fscanf(f, ";%29[^;];%d;%lf", s->courses[i].name,
                       &s->courses[i].credit, &s->courses[i].score) != 3)
                ok = 0;
        }
        if (!ok) break;
        calcGPA(s);
        (*count)++;
    }
    fclose(f);
    return 1;
}

int saveStudents(const struct Student *arr, int count)
{
    FILE *f = fopen(DATA_FILE, "w");
    int i, j;
    if (f == NULL) return 0;
    for (i = 0; i < count; i++) {
        fprintf(f, "%s;%s;%d", arr[i].id, arr[i].name, arr[i].courseCount);
        for (j = 0; j < arr[i].courseCount; j++)
            fprintf(f, ";%s;%d;%.1f", arr[i].courses[j].name,
                    arr[i].courses[j].credit, arr[i].courses[j].score);
        fprintf(f, "\n");
    }
    fclose(f);
    return 1;
}

void addStudent(struct Student *arr, int *count)
{
    struct Student s;
    int i;
    char label[40];

    if (*count >= MAX_STUDENTS) {
        printf("Оюутны жагсаалт дүүрсэн.\n");
        return;
    }
    memset(&s, 0, sizeof s);
    readLine("Оюутны ID: ", s.id, sizeof s.id);
    if (findById(arr, *count, s.id) >= 0) {
        printf("Энэ ID аль хэдийн бүртгэлтэй.\n");
        return;
    }
    readLine("Нэр: ", s.name, sizeof s.name);
    s.courseCount = readInt("Хичээлийн тоо (1-6): ", 1, MAX_COURSES);
    for (i = 0; i < s.courseCount; i++) {
        sprintf(label, "%d-р хичээлийн нэр: ", i + 1);
        readLine(label, s.courses[i].name, sizeof s.courses[i].name);
        s.courses[i].credit = readInt("  Кредит (1-6): ", 1, 6);
        s.courses[i].score  = readDouble("  Оноо (0-100): ", 0, 100);
    }
    calcGPA(&s);
    arr[*count] = s;
    (*count)++;
    printf("Нэмэгдлээ. Голч дүн: %.2f\n", s.gpa);
    saveStudents(arr, *count);
}

void printAll(const struct Student *arr, int count)
{
    int i;
    if (count == 0) {
        printf("Бүртгэлтэй оюутан байхгүй.\n");
        return;
    }
    printf("\n%-4s %-12s %-40s %s\n", "№", "ID", "Нэр", "Голч");
    for (i = 0; i < count; i++)
        printf("%-4d %-12s %-40s %.2f\n", i + 1, arr[i].id, arr[i].name, arr[i].gpa);
}

/* Шугаман хайлт: ID-аар. Олдвол индекс, үгүй бол -1. */
int findById(const struct Student *arr, int count, const char *id)
{
    int i;
    for (i = 0; i < count; i++)
        if (strcmp(arr[i].id, id) == 0)
            return i;
    return -1;
}

/* Нэрийн хэсгээр хайна (strstr). */
void searchByName(const struct Student *arr, int count)
{
    char key[40];
    int i, found = 0;
    readLine("Нэрийн хэсэг: ", key, sizeof key);
    for (i = 0; i < count; i++) {
        if (strstr(arr[i].name, key) != NULL) {
            printf("%s | %s | голч %.2f\n", arr[i].id, arr[i].name, arr[i].gpa);
            found++;
        }
    }
    if (!found) printf("Олдсонгүй.\n");
}

/* Bubble sort: голч дүнгээр буурахаар. */
void sortByGpa(struct Student *arr, int count)
{
    int i, j;
    struct Student tmp;
    for (i = 0; i < count - 1; i++)
        for (j = 0; j < count - 1 - i; j++)
            if (arr[j].gpa < arr[j + 1].gpa) {
                tmp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = tmp;
            }
}

void printTranscript(const struct Student *s)
{
    int i;
    printf("\n--- ДҮНГИЙН ХУУДАС ---\n");
    printf("ID: %s\nНэр: %s\n", s->id, s->name);
    printf("%-30s %-8s %-8s %s\n", "Хичээл", "Кредит", "Оноо", "Дүн");
    for (i = 0; i < s->courseCount; i++)
        printf("%-30s %-8d %-8.1f %.1f\n", s->courses[i].name,
               s->courses[i].credit, s->courses[i].score,
               gradePoint(s->courses[i].score));
    printf("Нийт кредит: %d\n", creditSum(s->courses, s->courseCount));
    printf("Голч дүн (GPA): %.2f\n", s->gpa);
}
