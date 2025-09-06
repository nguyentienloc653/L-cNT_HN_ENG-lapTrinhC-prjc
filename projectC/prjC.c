#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

struct Course {
    char code[10];
    char name[30];
};

struct Date {
    int day, month, year;
};

struct Student {
    int id;
    char name[50];
    char email[50];
    char phone[20];
    char password[20];
    struct Date dateOfBirth;
    bool gender;
    int courseCount;
    struct Course courses[10]; 
};

struct Student* studentList = NULL;
int studentCount = 0;
int studentCapacity = 10;


void studentMenu();
void addStudent();
void showAllStudents();
void editStudent();
void deleteStudent();
void searchStudent();
void sortByNameAscending();
void sortByNameDescending();
void loadStudentsFromFile();
void saveStudentsToFile();
void sortStudentMenu();


struct Teacher {
    int id;
    char name[50];
    char email[50];
    char phone[20];
    char password[20];
    struct Date dateOfBirth;
    bool gender;
    char subject[30];
};

struct Teacher* teacherList = NULL;
int teacherCount = 0;
int teacherCapacity = 10;

void teacherMenu();
void addTeacher();
void showAllTeachers();
void loadTeachersFromFile();
void saveTeachersToFile();
void editTeacher();
void deleteTeacher();
void searchTeacher();
void sortTeacherMenu();
void sortTeacherByNameAscending();
void sortTeacherByNameDescending();

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}


bool isValidEmail(const char* email) {
    int atCount = 0;
    int length = strlen(email);

    if (length < 5) return false;

    if (email[0] == '@' || email[length - 1] == '@') return false;
    if (email[0] == '.' || email[length - 1] == '.') return false;

    const char* atPos = NULL;
	int i;
    for (i = 0; i < length; i++) {
        if (isspace(email[i])) return false;

        if (email[i] == '@') {
            atCount++;
            atPos = &email[i];
        }
    }

    if (atCount != 1) return false;

    if (strchr(atPos, '.') == NULL) return false;

    return true;
}

char* strcasestr_custom(const char* haystack, const char* needle) {
    if (!*needle) return (char*)haystack;
    for (; *haystack; haystack++) {
        const char* h = haystack;
        const char* n = needle;
        while (*h && *n && tolower((unsigned char)*h) == tolower((unsigned char)*n)) {
            h++;
            n++;
        }
        if (!*n) return (char*)haystack;
    }
    return NULL;
}

int strcasecmp_custom(const char* s1, const char* s2) {
    while (*s1 && *s2) {
        int c1 = tolower((unsigned char)*s1);
        int c2 = tolower((unsigned char)*s2);
        if (c1 != c2) return c1 - c2;
        s1++;
        s2++;
    }
    return tolower((unsigned char)*s1) - tolower((unsigned char)*s2);
}

int main() {
    studentList = malloc(sizeof(struct Student) * studentCapacity);
    loadStudentsFromFile();
	teacherList = malloc(teacherCapacity * sizeof(struct Teacher));
    loadTeachersFromFile();
	
    int choose = 0;
    do {
        printf("\n             MENU\n");
        printf("=================================\n");
        printf("1. Admin\n");
        printf("2. Quan ly sinh vien\n");
        printf("3. Quan ly giao vien\n");
        printf("4. Quan ly lop\n");
        printf("5. Thoat\n");
        printf("=================================\n");
        printf("Nhap lua chon cua ban: ");
        scanf("%d", &choose);
        int c;
    	while ((c = getchar()) != '\n' && c != EOF);

        switch (choose) {
            case 1:
                // Chuc nang Admin
                break;
            case 2:
                studentMenu();
                break;
            case 3:
            	teacherMenu();
                // Chuc nang Teacher
                break;
                case 4:
            	
                // quan li lop
                break;
            case 5:
                saveStudentsToFile();
                printf("\nExit......\n");
                break;
            default:
                printf("Lua chon khong hop le!\n");
        }
    } while (choose != 5);

    free(studentList);
    return 0;
}

void studentMenu() {
    int choice;
    do {
        printf("\n\t\tSTUDENT MENU\n");
        printf("========================================\n");
        printf("[1] Them sinh vien.\n");
        printf("[2] Hien thi toan bo sinh vien.\n");
        printf("[3] Tim kiem sinh vien.\n");
        printf("[4] Sua sinh vien.\n");
        printf("[5] Xoa sinh vien.\n");
        printf("[6] Sap xep sinh theo ten.\n");
        printf("[0] Thoat.\n");
        printf("========================================\n");
        printf("Nhap lua chon cua ban: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                addStudent();
                saveStudentsToFile();
                break;
            case 2:
                showAllStudents();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                editStudent();
                saveStudentsToFile();
                break;
            case 5:
                deleteStudent();
                saveStudentsToFile();
                break;
            case 6:
            	sortStudentMenu();
			    break;    
            case 0:
                printf("Dang thoat chuong trinh...\n");
                break;
            default:
                printf("Khong hop le.\n");
        }

    } while (choice != 0);
}

void loadStudentsFromFile() {
    FILE* file = fopen("students.bin", "rb");
    if (file == NULL) {
        printf("Khong the mo tep hoac chua co du lieu.\n");
        return;
    }

    fread(&studentCount, sizeof(int), 1, file);
    studentList = realloc(studentList, studentCount * sizeof(struct Student));
    fread(studentList, sizeof(struct Student), studentCount, file);

    fclose(file);
}


void saveStudentsToFile() {
    FILE* file = fopen("students.bin", "wb");
    if (file == NULL) {
        printf("Khong the mo tep de ghi!\n");
        return;
    }

    fwrite(&studentCount, sizeof(int), 1, file);
    fwrite(studentList, sizeof(struct Student), studentCount, file);

    fclose(file);
}



void addStudent() {
    if (studentCount >= studentCapacity) {
        studentCapacity *= 2;
        struct Student* temp = realloc(studentList, studentCapacity * sizeof(struct Student));
        if (!temp) {
            printf("Khong du bo nho!\n");
            return;
        }
        studentList = temp;
    }

    struct Student s;
    bool idExists;

    printf("\n**** Them sinh vien ****\n");

    // Nhap ID
    do {
        idExists = false;
        char buffer[20];
        printf("Nhap vao ID: ");
        fgets(buffer, sizeof(buffer), stdin);

        if (sscanf(buffer, "%d", &s.id) != 1) {
            printf("ID khong hop le. Vui long nhap lai.\n");
            continue;
        }

	int i;
        for (i = 0; i < studentCount; i++) {
            if (studentList[i].id == s.id) {
                idExists = true;
                printf("ID da ton tai.\n");
                break;
            }
        }
    } while (idExists);

    // Nhap Name
    printf("Nhap vao Name: ");
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = 0;

    // Nhap Email
    do {
        printf("Nhap vao Email: ");
        fgets(s.email, sizeof(s.email), stdin);
        s.email[strcspn(s.email, "\n")] = 0;

        if (!isValidEmail(s.email)) {
            printf("Email khong hop le\n");
        }
    } while (!isValidEmail(s.email));

    // Nhap Phone
    while (1) {
        printf("Nhap vao Phone: ");
        fgets(s.phone, sizeof(s.phone), stdin);
        s.phone[strcspn(s.phone, "\n")] = 0;

        bool valid = true;
        int len = strlen(s.phone);

        if (len != 10 || s.phone[0] != '0') {
            valid = false;
        } else {
        	int i;
            for (i= 0; i < len; i++) {
                if (s.phone[i] < '0' || s.phone[i] > '9') {
                    valid = false;
                    break;
                }
            }
        }

        if (!valid) {
            printf("So dien thoai khong hop le. Vui long nhap lai.\n");
        } else {
            break;
        }
    }

    // Nhap so khoa hoc
    int courseCount;
    while (1) {
        char buffer[20];
        printf("So khoa hoc: ");
        fgets(buffer, sizeof(buffer), stdin);

        if (sscanf(buffer, "%d", &courseCount) != 1 || courseCount < 0 || courseCount > 10) {
            printf("So luong khong hop le. Vui long nhap lai.\n");
        } else {
            break;
        }
    }
    s.courseCount = courseCount;

    // Nhap danh sach khoa hoc
    int i;
	for ( i = 0; i < s.courseCount; i++) {
        printf("Nhap vao %d Code khoa hoc: ", i + 1);
        fgets(s.courses[i].code, sizeof(s.courses[i].code), stdin);
        s.courses[i].code[strcspn(s.courses[i].code, "\n")] = 0;

        printf("Nhap vao %d Ten khoa hoc: ", i + 1);
        fgets(s.courses[i].name, sizeof(s.courses[i].name), stdin);
        s.courses[i].name[strcspn(s.courses[i].name, "\n")] = 0;
    }

    // Thêm vào danh sách
    studentList[studentCount++] = s;

    printf("\nThem thanh cong.\n");

    
    char c;
    do {
        printf("\nGo back(b)? or Exit(0)?: ");
        if (scanf(" %c", &c) != 1) {
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();
        if (c == '0') exit(0);
        if (c == 'b') studentMenu();
    } while (c != 'b' && c != '0');
}


void showAllStudents() {
    if (studentCount == 0) {
        printf("Danh sach sinh vien trong!\n");
        return;
    }

    printf("\n**** ALL Students ****\n");
    printf("+----+----------------------+--------------------------+-------------------+-------------+\n");
    printf("| ID | Name                 | Email                    | Phone             | NO.Course   |\n");
    printf("+====+======================+==========================+===================+=============+\n");
    int i;
	for (i = 0; i < studentCount; i++) {
        struct Student s = studentList[i];
        printf("| %-2d | %-20s | %-24s | %-17s | %-11d |\n",
               s.id, s.name, s.email, s.phone, s.courseCount);
    }

    printf("+----+----------------------+--------------------------+-------------------+-------------+\n");

    char c;
    do {
        printf("Go back(b)? or Exit(0)?: ");
        scanf(" %c", &c);
        getchar();
    } while (c != 'b' && c != '0');
}

void editStudent() {
    int id;
    printf("\nEnter student ID to edit: ");
    scanf("%d", &id);
    clearInputBuffer();

    int found = -1;
    int i;
    for (i = 0; i < studentCount; i++) {
        if (studentList[i].id == id) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Khong tim thay sinh vien voi ID %d\n", id);
        return;
    }

    struct Student* s = &studentList[found];

    printf("Da tim thay sinh vien. Tien hanh cap nhat...\n");

    printf("Ten cu: %s\n", s->name);
    printf("Nhap vao ten moi: ");
    fgets(s->name, sizeof(s->name), stdin);
    s->name[strcspn(s->name, "\n")] = 0;


    do {
        printf("Email cu: %s\n", s->email);
        printf("Nhap vao Email moi: ");
        fgets(s->email, sizeof(s->email), stdin);
        s->email[strcspn(s->email, "\n")] = 0;

        if (!isValidEmail(s->email)) {
            printf("Email khong hop le! Vui long nhap lai.\n");
        }
    } while (!isValidEmail(s->email));

    do {
        printf("So dien thoai cu: %s\n", s->phone);
        printf("Nhap vao so dien thoai moi: ");
        fgets(s->phone, sizeof(s->phone), stdin);
        s->phone[strcspn(s->phone, "\n")] = 0;

        bool valid = true;
        int len = strlen(s->phone);

        if (len != 10 || s->phone[0] != '0') {
            valid = false;
        } else {
        	int i;
            for (i = 0; i < len; i++) {
                if (s->phone[i] < '0' || s->phone[i] > '9') {
                    valid = false;
                    break;
                }
            }
        }

        if (!valid) {
            printf("So dien thoai khong hop le! Vui long nhap lai.\n");
        } else {
            break;
        }
    } while (1);

	 char buffer[20];
    int newCourseCount;

    while (1) {
        printf("Nhap vao so mon hoc moi: ");
        fgets(buffer, sizeof(buffer), stdin);
        if (sscanf(buffer, "%d", &newCourseCount) != 1 || newCourseCount < 0 || newCourseCount > 10) {
            printf("So luong khong hop le. Vui long nhap lai.\n");
        } else {
            break;
        }
    }
    s->courseCount = newCourseCount;
    
    if (s->courseCount > 10) s->courseCount = 10;
    for (i = 0; i < s->courseCount; i++) {
    printf("Nhap vao %d Code khoa hoc: ", i + 1);
    clearInputBuffer(); 
    fgets(s->courses[i].code, sizeof(s->courses[i].code), stdin);
    s->courses[i].code[strcspn(s->courses[i].code, "\n")] = 0;

    printf("Nhap vao %d ten khoa hoc: ", i + 1);
    fgets(s->courses[i].name, sizeof(s->courses[i].name), stdin);
    s->courses[i].name[strcspn(s->courses[i].name, "\n")] = 0;
}

    printf("\n? Cap nhat thong tin sinh vien thanh cong.\n");

    char c;
    do {
        printf("Quay lai menu (b)? Thoat (0)? ");
        scanf(" %c", &c);
        getchar();
    } while (c != 'b' && c != '0');
}

void deleteStudent() {
    int id;
    printf("\nNhap ID sinh vien can xoa: ");
    scanf("%d", &id);
    clearInputBuffer();

    int found = -1;
    int i;
	for (i = 0; i < studentCount; i++) {
        if (studentList[i].id == id) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Khong tim thay sinh vien co ID %d.\n", id);
        return;
    }

    char confirm;
    printf("Ban co chac muon xoa sinh vien %s? (y/n): ", studentList[found].name);
    scanf(" %c", &confirm);
    clearInputBuffer();

    if (confirm != 'y' && confirm != 'Y') {
        printf("Huy xoa sinh vien.\n");
        return;
    }

    for (i = found; i < studentCount - 1; i++) {
        studentList[i] = studentList[i + 1];
    }

    studentCount--;

    printf("Da xoa sinh vien co ID %d.\n", id);

    char c;
    do {
        printf("Quay lai menu (b)? Thoat (0)? ");
        scanf(" %c", &c);
        getchar();
    } while (c != 'b' && c != '0');
}

void searchStudent() {
    if (studentCount == 0) {
        printf("Danh sach sinh vien trong!\n");
        return;
    }

    char key[50];
    printf("Nhap ten ban muon tim: ");
    fgets(key, sizeof(key), stdin);
    key[strcspn(key, "\n")] = 0;

    bool found = false;

    printf("\nKet qua tim kiem:\n");
    printf("+----+----------------------+--------------------------+-------------------+-------------+\n");
    printf("| ID | Name                 | Email                    | Phone             | NO.Course   |\n");
    printf("+====+======================+==========================+===================+=============+\n");

    int i;
    for (i = 0; i < studentCount; i++) {
        if (strstr(studentList[i].name, key) != NULL) {
            struct Student s = studentList[i];
            printf("| %-2d | %-20s | %-24s | %-17s | %-11d |\n",
                   s.id, s.name, s.email, s.phone, s.courseCount);
            found = true;
        }
    }

    if (!found) {
        printf("Khong tim thay sinh vien nao co ten chua '%s'\n", key);
    }

    printf("+----+----------------------+--------------------------+-------------------+-------------+\n");

    char c;
    do {
        printf("Quay lai menu (b)? Thoat (0)? ");
        scanf(" %c", &c);
        getchar();
    } while (c != 'b' && c != '0');
}

void sortStudentMenu() {
    int choice;
    printf("\nChon cach sap xep:\n");
    printf("[1] Theo ten (A->Z)\n");
    printf("[2] Theo ten (Z->A)\n");
    printf("Nhap lua chon: ");
    scanf("%d", &choice);
    getchar();

    switch (choice) {
        case 1:
            sortByNameAscending();
            break;
        case 2:
        	sortByNameDescending();
            break;
        default:
            printf("Lua chon khong hop le.\n");
            return;
    }

}

void sortByNameAscending() {
    if (studentCount == 0) {
        printf("Danh sach sinh vien trong!\n");
        return;
    }

    struct Student* copyList = malloc(sizeof(struct Student) * studentCount);
    if (!copyList) {
        printf("Khong du bo nho!\n");
        return;
    }
	int i;
	int j;
    for (i = 0; i < studentCount; i++) {
        copyList[i] = studentList[i];
    }
    for (i = 0; i < studentCount - 1; i++) {
        for (j = i + 1; j < studentCount; j++) {
            if (strcmp(copyList[i].name, copyList[j].name) > 0) {
                struct Student temp = copyList[i];
                copyList[i] = copyList[j];
                copyList[j] = temp;
            }
        }
    }

    printf("\nDanh sach sinh vien theo ten (A-Z):\n");
    printf("+----+----------------------+--------------------------+-------------------+-------------+\n");
    printf("| ID | Name                 | Email                    | Phone             | NO.Course   |\n");
    printf("+====+======================+==========================+===================+=============+\n");
    for (i = 0; i < studentCount; i++) {
        struct Student s = copyList[i];
        printf("| %-2d | %-20s | %-24s | %-17s | %-11d |\n",
               s.id, s.name, s.email, s.phone, s.courseCount);
    }
    printf("+----+----------------------+--------------------------+-------------------+-------------+\n");

    free(copyList);

    char c;
    do {
        printf("Quay lai menu (b)? Thoat (0)? ");
        scanf(" %c", &c);
        getchar();
    } while (c != 'b' && c != '0');
}

void sortByNameDescending() {
    if (studentCount == 0) {
        printf("Danh sach sinh vien trong!\n");
        return;
    }

    struct Student* copyList = malloc(sizeof(struct Student) * studentCount);
    if (!copyList) {
        printf("Khong du bo nho!\n");
        return;
    }

    int i, j;
    for (i = 0; i < studentCount; i++) {
        copyList[i] = studentList[i];
    }

    for (i = 0; i < studentCount - 1; i++) {
        for (j = i + 1; j < studentCount; j++) {
            if (strcmp(copyList[i].name, copyList[j].name) < 0) { 
                struct Student temp = copyList[i];
                copyList[i] = copyList[j];
                copyList[j] = temp;
            }
        }
    }

    printf("\nDanh sach sinh vien theo ten (Z-A):\n");
    printf("+----+----------------------+--------------------------+-------------------+-------------+\n");
    printf("| ID | Name                 | Email                    | Phone             | NO.Course   |\n");
    printf("+====+======================+==========================+===================+=============+\n");
    for (i = 0; i < studentCount; i++) {
        struct Student s = copyList[i];
        printf("| %-2d | %-20s | %-24s | %-17s | %-11d |\n",
               s.id, s.name, s.email, s.phone, s.courseCount);
    }
    printf("+----+----------------------+--------------------------+-------------------+-------------+\n");

    free(copyList);

    char c;
    do {
        printf("Quay lai menu (b)? Thoat (0)? ");
        scanf(" %c", &c);
        getchar();
    } while (c != 'b' && c != '0');
}

// giao vien 

void teacherMenu() {
    int choice;
    do {
        printf("\n\t\tTEACHER MENU\n");
        printf("========================================\n");
        printf("[1] Them giao vien.\n");
        printf("[2] Hien thi toan bo giao vien.\n");
        printf("[3] Tim kiem giao vien.\n");
        printf("[4] Sua giao vien.\n");
        printf("[5] Xoa giao vien.\n");
        printf("[6] Sap xep giao vien theo ten.\n");
        printf("[0] Thoat.\n");
        printf("========================================\n");
        printf("Nhap lua chon cua ban: ");
        scanf("%d", &choice);
        clearInputBuffer();

        switch (choice) {
            case 1: 
                addTeacher(); 
                saveTeachersToFile();
                break;
            case 2: 
                showAllTeachers(); 
                break;
            case 3: 
                searchTeacher(); 
                break;
            case 4: 
                editTeacher();
                saveTeachersToFile();
                break;
            case 5:
                deleteTeacher();  
                saveTeachersToFile();
                break;
            case 6:
                
                break;
            case 0: 
                printf("Dang thoat menu giao vien...\n"); 
                break;
            default: 
                printf("Khong hop le.\n");
        }
    } while (choice != 0);
}

void loadTeachersFromFile() {
    FILE *file = fopen("teachers.bin", "rb");
    if (file == NULL) {
        teacherCount = 0;
        return;
    }

    if (fread(&teacherCount, sizeof(int), 1, file) != 1) {
        teacherCount = 0;
        fclose(file);
        return;
    }

    teacherList = realloc(teacherList, teacherCount * sizeof(struct Teacher));
    if (teacherList == NULL && teacherCount > 0) {
        printf("Khong du bo nho!\n");
        exit(1);
    }

    fread(teacherList, sizeof(struct Teacher), teacherCount, file);
    fclose(file);
}

void saveTeachersToFile() {
    FILE* file = fopen("teachers.bin", "wb");
    if (file == NULL) return;
    fwrite(&teacherCount, sizeof(int), 1, file);
    fwrite(teacherList, sizeof(struct Teacher), teacherCount, file);
    fclose(file);
}

void addTeacher() {
    if (teacherCount >= teacherCapacity) {
        teacherCapacity *= 2;
        teacherList = realloc(teacherList, teacherCapacity * sizeof(struct Teacher));
    }

    struct Teacher t;
    bool idExists;

    do {
        idExists = false;
        printf("Nhap ID giao vien: ");
        scanf("%d", &t.id);
        clearInputBuffer();
    
        int i;
		for (i = 0; i < teacherCount; i++) {
            if (teacherList[i].id == t.id) {
                printf("ID da ton tai!\n");
                idExists = true;
                break;
            }
        }
    } while (idExists);

    printf("Nhap ten: ");
    fgets(t.name, sizeof(t.name), stdin);
    t.name[strcspn(t.name, "\n")] = 0;
    
    do {
        printf("Nhap email: ");
        fgets(t.email, sizeof(t.email), stdin);
        t.email[strcspn(t.email, "\n")] = 0;
        if (!isValidEmail(t.email)) printf("Email khong hop le!\n");
    } while (!isValidEmail(t.email));

    do {
        printf("Nhap sdt: ");
        fgets(t.phone, sizeof(t.phone), stdin);
        t.phone[strcspn(t.phone, "\n")] = 0;
    } while (strlen(t.phone) != 10 || t.phone[0] != '0');

    printf("Nhap mon giang day: ");
    fgets(t.subject, sizeof(t.subject), stdin);
    t.subject[strcspn(t.subject, "\n")] = 0;

    teacherList[teacherCount++] = t;
    printf("Them giao vien thanh cong!\n");
}

void showAllTeachers() {
    if (teacherCount == 0) {
        printf("Danh sach giao vien trong!\n");
        return;
    }

    printf("\n**** ALL Teachers ****\n");
    printf("+----+----------------------+--------------------------+-------------------+-----------------+\n");
    printf("| ID | Name                 | Email                    | Phone             | Subject         |\n");
    printf("+====+======================+==========================+===================+=================+\n");
    int i;
	for (i = 0; i < teacherCount; i++) {
        struct Teacher t = teacherList[i];
        printf("| %-2d | %-20s | %-24s | %-17s | %-15s |\n",
               t.id, t.name, t.email, t.phone, t.subject);
    }
    printf("+----+----------------------+--------------------------+-------------------+-----------------+\n");
}

void editTeacher() {
    int id;
    printf("Nhap ID giao vien can sua: ");
    scanf("%d", &id);
    clearInputBuffer();

    int found = -1;
    int i;
	for (i = 0; i < teacherCount; i++) {
        if (teacherList[i].id == id) { found = i; break; }
    }

    if (found == -1) {
        printf("Khong tim thay giao vien.\n");
        return;
    }

    struct Teacher* t = &teacherList[found];

    printf("Ten cu: %s\nNhap ten moi: ", t->name);
    fgets(t->name, sizeof(t->name), stdin);
    t->name[strcspn(t->name, "\n")] = 0;

    do {
        printf("Email cu: %s\nNhap email moi: ", t->email);
        fgets(t->email, sizeof(t->email), stdin);
        t->email[strcspn(t->email, "\n")] = 0;
    } while (!isValidEmail(t->email));

    do {
        printf("SDT cu: %s\nNhap sdt moi: ", t->phone);
        fgets(t->phone, sizeof(t->phone), stdin);
        t->phone[strcspn(t->phone, "\n")] = 0;
    } while (strlen(t->phone) != 10 || t->phone[0] != '0');

    printf("Mon cu: %s\nNhap mon moi: ", t->subject);
    fgets(t->subject, sizeof(t->subject), stdin);
    t->subject[strcspn(t->subject, "\n")] = 0;

    printf("Cap nhat giao vien thanh cong!\n");
}

void searchTeacher() {
    char name[50];
    printf("Nhap ten giao vien can tim: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    int found = 0;

    printf("\nKet qua tim kiem:\n");
    printf("+----+----------------+----------------+------------+------------+\n");
    printf("| ID | Name           | Email          | Phone      | Subject    |\n");
    printf("+----+----------------+----------------+------------+------------+\n");
	int i;
    for (i = 0; i < teacherCount; i++) {
        if (strstr(teacherList[i].name, name) != NULL) { 
            printf("| %-2d | %-14s | %-14s | %-10s | %-10s |\n",
                   teacherList[i].id,
                   teacherList[i].name,
                   teacherList[i].email,
                   teacherList[i].phone,
                   teacherList[i].subject);
            found = 1;
        }
    }

    if (!found) {
        printf("| %-54s |\n", "Khong tim thay giao vien.");
    }

    printf("+----+----------------+----------------+------------+------------+\n");
}


void deleteTeacher() {
    int id;
    printf("Nhap ID giao vien can xoa: ");
    scanf("%d", &id);
    clearInputBuffer();

    int found = -1;
    int i;
	for (i = 0; i < teacherCount; i++) {
        if (teacherList[i].id == id) { found = i; break; }
    }

    if (found == -1) {
        printf("Khong tim thay giao vien.\n");
        return;
    }

    char confirm;
    printf("Ban co chac muon xoa giao vien %s? (y/n): ", teacherList[found].name);
    scanf(" %c", &confirm);
    clearInputBuffer();

    if (confirm != 'y' && confirm != 'Y') {
        printf("Huy xoa.\n");
        return;
    }

	
    for (i = found; i < teacherCount - 1; i++) {
        teacherList[i] = teacherList[i + 1];
    }
    teacherCount--;

    printf("Xoa giao vien thanh cong!\n");
}





