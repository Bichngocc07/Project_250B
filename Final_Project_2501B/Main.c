#define MAX_STUDENTS 100
#define FILENAME "students.csv"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct {
    char studentId[10];
    char name[50];
    char classroomId[10];
    char email[50];
    char phone[15];
    char birthDate[15];
    char gender[10];
} Student;

void startTheProgram(void);
void menuAdmin(void);
void studentManagement(void);
void printStudents(Student students[], int n);
void invalidSelection(void);
void endOfTheProgram(void);
void addStudentInfo(Student students[], int *n);
void searchStudentByName(Student students[], int n);
void enOrReturn(void);
void editStudent(Student students[], int n);
void deleteStudent(Student students[], int *n);
int loadFromFile(Student students[], const char *filename);
void saveToFile(Student students[], int n, const char *filename);
int isDuplicateId(Student students[], int n, char id[]);
int isValidPhoneNumber(const char *phone);
int isValidDate(const char *date);

void startTheProgram(void) {
    printf("***He Thong Quan Ly Sinh Vien Bang C***\n");
    printf("\n");
    printf("           CHON VAI TRO CUA BAN\n");
    printf("=======================================\n");
    printf(" [1] Sinh vien.\n");
    printf(" [2] Quan tri vien.\n");
    printf(" [3] Giao vien.\n");
    printf(" [0] Thoat chuong trinh.\n");
    printf("=======================================\n");
}

void menuAdmin(void) {
    printf("***He Thong Quan Ly Sinh Vien Bang C***\n");
    printf("\n");
    printf("                MENU\n");
    printf("==========================================\n");
    printf(" [1] Quan ly sinh vien.\n");
    printf(" [2] Quan ly lop hoc.\n");
    printf(" [3] Quan ly giao vien.\n");
    printf(" [6] Thoat chuong trinh.\n");
    printf("==========================================\n");
}

void studentManagement(void) {
    // system("cls"); // B? comment n?u mu?n xóa màn h?nh (ph? thu?c h? ði?u hành)
    printf("***He Thong Quan Ly Sinh Vien Bang C***\n");
    printf("\n");
    printf("            MENU SINH VIEN\n");
    printf("==========================================\n");
    printf(" [1] Them sinh vien moi.\n");
    printf(" [2] Hien thi tat ca sinh vien.\n");
    printf(" [3] Tim kiem sinh vien.\n");
    printf(" [4] Chinh sua thong tin sinh vien.\n");
    printf(" [5] Xoa sinh vien.\n");
    printf(" [0] Thoat chuong trinh.\n");
    printf("==========================================\n");
}

void printStudents(Student students[], int n) {
    printf("\n");
    printf("       **** DANH SACH SINH VIEN ****\n\n");
    printf("|=======|==================|==============|=======================|===============|============|========|\n");
    printf("|   ID  |     Name         | classroomId  |        Email          |    Phone      | birthDate  | gender |\n");
    printf("|=======|==================|==============|=======================|===============|============|========|\n");

    for (int i = 0; i < n; i++) {
        printf("| %-5s | %-16s | %-12s | %-21s | %-13s | %-10s | %-6s |\n",
               students[i].studentId,
               students[i].name,
               students[i].classroomId,
               students[i].email,
               students[i].phone,
               students[i].birthDate,
               students[i].gender);
        printf("|=======|==================|==============|=======================|===============|============|========|\n");
    }
    printf("\n");
}

void invalidSelection(void) {
    printf("\n");
    printf("========== Lua chon khong hop le ==========\n");
    printf("\n");
}

void endOfTheProgram(void) {
    printf("\n");
    printf("=============== Cam on ban ================\n");
    printf("============ Hen gap lai som ==============\n");
    printf("\n");
}

void addStudentInfo(Student students[], int *n) {
    if (*n >= MAX_STUDENTS) {
        printf("Loi: Danh sach sinh vien da day!\n");
        return;
    }
    int numToAdd;
    printf("   **** Them sinh vien moi ****\n\n");
    printf("Nhap so luong sinh vien muon them: ");
    scanf("%d", &numToAdd);
    while (getchar() != '\n' && getchar() != EOF); // Xóa b? ð?m

    if (*n + numToAdd > MAX_STUDENTS) {
        printf("Loi: So luong sinh vien vuot qua gioi han (%d)!\n", MAX_STUDENTS);
        return;
    }

    for (int i = 0; i < numToAdd; i++) {
        printf("\n--- Nhap thong tin sinh vien thu %d ---\n", i + 1);

        char id[10];
        while (1) {
            printf("Nhap ma sinh vien (ID): ");
            fgets(id, sizeof(id), stdin);
            id[strcspn(id, "\n")] = '\0';
            if (isDuplicateId(students, *n, id)) {
                printf("Loi: ID da ton tai. Vui long nhap lai!\n");
            } else if (strlen(id) == 0) {
                printf("Loi: ID khong duoc de trong. Vui long nhap lai!\n");
            } else {
                break;
            }
        }
        strcpy(students[*n].studentId, id);

        do {
            printf("Nhap ten sinh vien: ");
            fgets(students[*n].name, sizeof(students[*n].name), stdin);
            students[*n].name[strcspn(students[*n].name, "\n")] = '\0';
            if (strlen(students[*n].name) == 0) {
                printf("Loi: Ten khong duoc de trong. Vui long nhap lai!\n");
            } else {
                break;
            }
        } while (1);

        do {
            printf("Nhap ma lop hoc: ");
            fgets(students[*n].classroomId, sizeof(students[*n].classroomId), stdin);
            students[*n].classroomId[strcspn(students[*n].classroomId, "\n")] = '\0';
            if (strlen(students[*n].classroomId) == 0) {
                printf("Loi: Ma lop khong duoc de trong. Vui long nhap lai!\n");
            } else {
                break;
            }
        } while (1);

        char phone[15];
        while (1) {
            printf("Nhap so dien thoai: ");
            fgets(phone, sizeof(phone), stdin);
            phone[strcspn(phone, "\n")] = '\0';
            if (!isValidPhoneNumber(phone)) {
                printf("Loi: So dien thoai khong hop le. Vui long nhap lai!\n");
            } else {
                break;
            }
        }
        strcpy(students[*n].phone, phone);

        char email[50];
        while (1) {
            printf("Nhap email: ");
            fgets(email, sizeof(email), stdin);
            email[strcspn(email, "\n")] = '\0';
            char *at = strchr(email, '@');
            char *dot = strrchr(email, '.');
            if (!at || !dot || at > dot) {
                printf("Loi: Email khong hop le. Vui long nhap lai!\n");
            } else {
                break;
            }
        }
        strcpy(students[*n].email, email);

        do {
            printf("Nhap ngay sinh (dd/mm/yyyy): ");
            fgets(students[*n].birthDate, sizeof(students[*n].birthDate), stdin);
            students[*n].birthDate[strcspn(students[*n].birthDate, "\n")] = '\0';
            if (!isValidDate(students[*n].birthDate)) {
                printf("Loi: Ngay sinh khong hop le. Vui long nhap lai!\n");
            } else {
                break;
            }
        } while (1);

        do {
            printf("Nhap gioi tinh (Nam/Nu): ");
            fgets(students[*n].gender, sizeof(students[*n].gender), stdin);
            students[*n].gender[strcspn(students[*n].gender, "\n")] = '\0';
            if (strcasecmp(students[*n].gender, "Nam") != 0 && strcasecmp(students[*n].gender, "Nu") != 0) {
                printf("Loi: Gioi tinh chi duoc nhap 'Nam' hoac 'Nu'. Vui long nhap lai!\n");
            } else {
                break;
            }
        } while (1);

        (*n)++;
        printf("Da them sinh vien thanh cong.\n");
    }
}

void searchStudentByName(Student students[], int n) {
    char name[50];
    int found = 0;

    printf("\n========== TIM KIEM SINH VIEN ==========\n");
    printf("Nhap ten sinh vien can tim: ");
    while (getchar() != '\n' && getchar() != EOF); // Xóa b? ð?m
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    for (int i = 0; i < n; i++) {
        if (strcasecmp(students[i].name, name) == 0) {
            if (!found) {
                printf("|=======|==================|==============|=======================|===============|===========|========|\n");
                printf("|   ID  |     Name         | classroomId  |        Email          |    Phone      | birthDate | gender |\n");
                printf("|=======|==================|==============|=======================|===============|===========|========|\n");
            }
            printf("| %-5s | %-16s | %-12s | %-21s | %-13s | %-9s | %-6s |\n",
                   students[i].studentId,
                   students[i].name,
                   students[i].classroomId,
                   students[i].email,
                   students[i].phone,
                   students[i].birthDate,
                   students[i].gender);
            found = 1;
        }
    }

    if (!found) {
        printf("Khong tim thay sinh vien voi ten \"%s\".\n", name);
    } else {
        printf("|=======|==================|==============|=======================|===============|===========|========|\n");
    }

    enOrReturn();
}

void enOrReturn(void) {
    char backExit;
    printf("\nNhan [O] de ket thuc hoac [B] de quay lai: ");
    while (getchar() != '\n' && getchar() != EOF); // Xóa b? ð?m
    scanf("%c", &backExit);
    while (getchar() != '\n' && getchar() != EOF); // Xóa '\n'

    if (backExit == 'O' || backExit == 'o') {
        endOfTheProgram();
        exit(0);
    } else if (backExit == 'B' || backExit == 'b') {
        printf("Quay lai menu truoc do...\n");
        return;
    } else {
        printf("Lua chon khong hop le. Vui long thu lai.\n");
        enOrReturn();
    }
}

void editStudent(Student students[], int n) {
    char position[10];
    int findIndex = -1;

    printf("**** Chinh sua thong tin sinh vien ****\n");
    printf("Nhap ma so sinh vien: ");
    while (getchar() != '\n' && getchar() != EOF); // Xóa b? ð?m
    fgets(position, sizeof(position), stdin);
    position[strcspn(position, "\n")] = '\0';

    for (int i = 0; i < n; i++) {
        if (strcmp(students[i].studentId, position) == 0) {
            findIndex = i;
            break;
        }
    }

    if (findIndex == -1) {
        printf("Khong tim thay sinh vien voi ID %s!\n", position);
    } else {
        printf("\nDa tim thay sinh vien. Nhap thong tin moi:\n");

        char newId[10];
        int idTrung;
        do {
            printf("Nhap ID moi: ");
            fgets(newId, sizeof(newId), stdin);
            newId[strcspn(newId, "\n")] = '\0';
            idTrung = 0;
            for (int j = 0; j < n; j++) {
                if (j != findIndex && strcmp(students[j].studentId, newId) == 0) {
                    idTrung = 1;
                    break;
                }
            }
            if (idTrung) {
                printf("Loi: ID '%s' da ton tai. Vui long nhap ID khac!\n", newId);
            } else if (strlen(newId) == 0) {
                printf("Loi: ID khong duoc de trong. Vui long nhap lai!\n");
            } else {
                break;
            }
        } while (1);
        strcpy(students[findIndex].studentId, newId);

        do {
            printf("Name:       ");
            fgets(students[findIndex].name, sizeof(students[findIndex].name), stdin);
            students[findIndex].name[strcspn(students[findIndex].name, "\n")] = '\0';
            if (strlen(students[findIndex].name) == 0) {
                printf("Loi: Ten khong duoc de trong. Vui long nhap lai!\n");
            } else {
                break;
            }
        } while (1);

        char email[50];
        do {
            printf("Email:      ");
            fgets(email, sizeof(email), stdin);
            email[strcspn(email, "\n")] = '\0';
            char *at = strchr(email, '@');
            char *dot = strrchr(email, '.');
            if (!at || !dot || at > dot) {
                printf("Loi: Email khong hop le. Vui long nhap lai!\n");
            } else {
                break;
            }
        } while (1);
        strcpy(students[findIndex].email, email);

        char phone[15];
        do {
            printf("Phone:      ");
            fgets(phone, sizeof(phone), stdin);
            phone[strcspn(phone, "\n")] = '\0';
            if (!isValidPhoneNumber(phone)) {
                printf("Loi: So dien thoai khong hop le. Vui long nhap lai!\n");
            } else {
                break;
            }
        } while (1);
        strcpy(students[findIndex].phone, phone);

        do {
            printf("Birth Date: ");
            fgets(students[findIndex].birthDate, sizeof(students[findIndex].birthDate), stdin);
            students[findIndex].birthDate[strcspn(students[findIndex].birthDate, "\n")] = '\0';
            if (!isValidDate(students[findIndex].birthDate)) {
                printf("Loi: Ngay sinh khong hop le. Vui long nhap lai!\n");
            } else {
                break;
            }
        } while (1);

        do {
            printf("Gender:     ");
            fgets(students[findIndex].gender, sizeof(students[findIndex].gender), stdin);
            students[findIndex].gender[strcspn(students[findIndex].gender, "\n")] = '\0';
            if (strcasecmp(students[findIndex].gender, "Nam") != 0 && strcasecmp(students[findIndex].gender, "Nu") != 0) {
                printf("Loi: Gioi tinh chi duoc nhap 'Nam' hoac 'Nu'. Vui long nhap lai!\n");
            } else {
                break;
            }
        } while (1);

        printf("Cap nhat thong tin sinh vien thanh cong.\n");
    }
}

void deleteStudent(Student students[], int *n) {
    char Id[10];
    int findIndex = -1;

    printf(" **** XOA SINH VIEN ****\n");
    printf("Nhap ID sinh vien can xoa: ");
    while (getchar() != '\n' && getchar() != EOF); // Xóa b? ð?m
    fgets(Id, sizeof(Id), stdin);
    Id[strcspn(Id, "\n")] = '\0';

    for (int i = 0; i < *n; i++) {
        if (strcmp(students[i].studentId, Id) == 0) {
            findIndex = i;
            break;
        }
    }

    if (findIndex == -1) {
        printf("Khong tim thay sinh vien voi ID: %s\n", Id);
        return;
    }

    printf("\n==> Da tim thay sinh vien:\n");
    printf("ID:         %s\n", students[findIndex].studentId);
    printf("Name:       %s\n", students[findIndex].name);
    printf("Email:      %s\n", students[findIndex].email);
    printf("Phone:      %s\n", students[findIndex].phone);
    printf("Birth Date: %s\n", students[findIndex].birthDate);
    printf("Gender:     %s\n", students[findIndex].gender);

    char confirm;
    printf("\nBan co chac muon xoa sinh vien nay? (Y/N): ");
    scanf("%c", &confirm);
    while (getchar() != '\n' && getchar() != EOF); // Xóa '\n'

    if (confirm == 'Y' || confirm == 'y') {
        for (int i = findIndex; i < *n - 1; i++) {
            students[i] = students[i + 1];
        }
        (*n)--;
        printf("Da xoa sinh vien co ID %s thanh cong.\n", Id);
    } else {
        printf("Da huy viec xoa sinh vien.\n");
    }
}

int loadFromFile(Student students[], const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) {
        printf("Khong the mo file %s de doc.\n", filename);
        return 0;
    }

    int count = 0;
    char line[512];

    while (fgets(line, sizeof(line), f) && count < MAX_STUDENTS) {
        char tempId[sizeof(students[0].studentId)];
        char tempName[sizeof(students[0].name)];
        char tempClass[sizeof(students[0].classroomId)];
        char tempEmail[sizeof(students[0].email)];
        char tempPhone[sizeof(students[0].phone)];
        char tempBirth[sizeof(students[0].birthDate)];
        char tempGender[sizeof(students[0].gender)];

        if (sscanf(line, "%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^\n]",
                   tempId, tempName, tempClass, tempEmail, tempPhone, tempBirth, tempGender) != 7) {
            printf("Loi: Dong du lieu khong hop le: %s", line);
            continue;
        }

        tempId[strcspn(tempId, "\r\n")] = 0;
        tempName[strcspn(tempName, "\r\n")] = 0;
        tempClass[strcspn(tempClass, "\r\n")] = 0;
        tempEmail[strcspn(tempEmail, "\r\n")] = 0;
        tempPhone[strcspn(tempPhone, "\r\n")] = 0;
        tempBirth[strcspn(tempBirth, "\r\n")] = 0;
        tempGender[strcspn(tempGender, "\r\n")] = 0;

        if (isDuplicateId(students, count, tempId)) {
            printf("Loi: ID %s trong file bi trung. Bo qua.\n", tempId);
            continue;
        }
        if (strlen(tempName) == 0) {
            printf("Loi: Ten sinh vien trong file rong. Bo qua.\n");
            continue;
        }
        if (!isValidPhoneNumber(tempPhone)) {
            printf("Loi: So dien thoai %s khong hop le. Bo qua.\n", tempPhone);
            continue;
        }
        char *at = strchr(tempEmail, '@');
        char *dot = strrchr(tempEmail, '.');
        if (!at || !dot || at > dot) {
            printf("Loi: Email %s khong hop le. Bo qua.\n", tempEmail);
            continue;
        }
        if (strcasecmp(tempGender, "Nam") != 0 && strcasecmp(tempGender, "Nu") != 0) {
            printf("Loi: Gioi tinh %s khong hop le. Bo qua.\n", tempGender);
            continue;
        }
        if (!isValidDate(tempBirth)) {
            printf("Loi: Ngay sinh %s khong hop le. Bo qua.\n", tempBirth);
            continue;
        }

        strcpy(students[count].studentId, tempId);
        strcpy(students[count].name, tempName);
        strcpy(students[count].classroomId, tempClass);
        strcpy(students[count].email, tempEmail);
        strcpy(students[count].phone, tempPhone);
        strcpy(students[count].birthDate, tempBirth);
        strcpy(students[count].gender, tempGender);

        count++;
    }

    fclose(f);
    return count;
}

void saveToFile(Student students[], int n, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) {
        printf("Khong the mo file %s de ghi.\n", filename);
        return;
    }

    for (int i = 0; i < n; i++) {
        fprintf(f, "%s,%s,%s,%s,%s,%s,%s\n",
                students[i].studentId,
                students[i].name,
                students[i].classroomId,
                students[i].email,
                students[i].phone,
                students[i].birthDate,
                students[i].gender);
    }

    fclose(f);
    printf("Da luu %d sinh vien vao file %s\n", n, filename);
}

int isDuplicateId(Student students[], int n, char id[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(students[i].studentId, id) == 0) return 1;
    }
    return 0;
}

int isValidPhoneNumber(const char *phone) {
    int len = strlen(phone);
    if (len < 9 || len > 11) return 0;

    for (int i = 0; i < len; i++) {
        if (phone[i] < '0' || phone[i] > '9') return 0;
    }
    return 1;
}

int isValidDate(const char *date) {
    int day, month, year;
    if (sscanf(date, "%d/%d/%d", &day, &month, &year) != 3) {
        return 0;
    }
    if (day < 1 || day > 31 || month < 1 || month > 12 || year < 1900 || year > 2025) {
        return 0;
    }
    return 1;
}

int main() {
    Student students[MAX_STUDENTS];
    int n = 0;
    int choice;

    n = loadFromFile(students, FILENAME);

    while (1) {
        startTheProgram();
        printf("Nhap lua chon: ");
        scanf("%d", &choice);
        while (getchar() != '\n' && getchar() != EOF); // Xóa b? ð?m

        switch (choice) {
            case 1:
                printf("Chuc nang sinh vien chua duoc trien khai.\n");
                enOrReturn();
                break;
            case 2:
                while (1) {
                    menuAdmin();
                    printf("Nhap lua chon: ");
                    scanf("%d", &choice);
                    while (getchar() != '\n' && getchar() != EOF); // Xóa b? ð?m

                    if (choice == 1) {
                        while (1) {
                            studentManagement();
                            printf("Nhap lua chon: ");
                            scanf("%d", &choice);
                            while (getchar() != '\n' && getchar() != EOF); // Xóa b? ð?m

                            switch (choice) {
                                case 1:
                                    addStudentInfo(students, &n);
                                    saveToFile(students, n, FILENAME);
                                    break;
                                case 2:
                                    printStudents(students, n);
                                    enOrReturn();
                                    break;
                                case 3:
                                    searchStudentByName(students, n);
                                    break;
                                case 4:
                                    editStudent(students, n);
                                    saveToFile(students, n, FILENAME);
                                    break;
                                case 5:
                                    deleteStudent(students, &n);
                                    saveToFile(students, n, FILENAME);
                                    break;
                                case 0:
                                    goto admin_menu;
                                default:
                                    invalidSelection();
                            }
                        }
                        admin_menu:;
                    } else if (choice == 2 || choice == 3) {
                        printf("Chuc nang chua duoc trien khai.\n");
                        enOrReturn();
                    } else if (choice == 6) {
                        endOfTheProgram();
                        return 0;
                    } else {
                        invalidSelection();
                    }
                }
                break;
            case 3:
                printf("Chuc nang giao vien chua duoc trien khai.\n");
                enOrReturn();
                break;
            case 0:
                endOfTheProgram();
                return 0;
            default:
                invalidSelection();
        }
    }

    return 0;
}
