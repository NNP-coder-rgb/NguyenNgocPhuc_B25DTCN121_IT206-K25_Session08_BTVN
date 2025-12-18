#include <stdio.h>
#include <string.h>

// Định nghĩa struct Student
struct Student {
    int id;
    char name[50];
    int age;
    float gpa;
};

// Hàm lưu danh sách sinh viên vào file
void saveToFile(struct Student students[], int n) {
    FILE *file = fopen("students.txt", "w");
    
    if (file == NULL) {
        printf("Khong the mo file de ghi!\n");
        return;
    }
    
    // Ghi tiêu đề
    fprintf(file, "=== DANH SACH SINH VIEN ===\n");
    fprintf(file, "+----+------------------+-----+-------+\n");
    fprintf(file, "| ID |      Name        | Age |  GPA  |\n");
    fprintf(file, "+----+------------------+-----+-------+\n");
    
    // Ghi thông tin từng sinh viên
    for (int i = 0; i < n; i++) {
        fprintf(file, "| %-2d | %-16s | %-3d | %5.2f |\n", 
                students[i].id, 
                students[i].name, 
                students[i].age, 
                students[i].gpa);
    }
    
    // Ghi dòng kết thúc
    fprintf(file, "+----+------------------+-----+-------+\n");
    fprintf(file, "\nTong so sinh vien: %d\n", n);
    
    fclose(file);
    printf("Da luu danh sach sinh vien vao file students.txt\n");
}

// Hàm đọc danh sách sinh viên từ file vào mảng
// Trả về: số lượng sinh viên đọc được
int loadFromFile(struct Student students[], int maxSize) {
    FILE *file = fopen("students.txt", "r");
    if (file == NULL) {
        printf("Khong the mo file de doc!\n");
        return 0;
    }

    char line[256];
    int count = 0;

    while (fgets(line, sizeof(line), file) != NULL && count < maxSize) {
        int id, age;
        float gpa;
        char name[50];

        // Cố gắng parse một dòng sinh viên theo đúng định dạng bảng
        if (sscanf(line, "| %d | %49[^|] | %d | %f |", &id, name, &age, &gpa) == 4) {
            // Xóa khoảng trắng ở cuối tên
            int len = (int)strlen(name);
            while (len > 0 && (name[len - 1] == ' ' || name[len - 1] == '\t')) {
                name[len - 1] = '\0';
                len--;
            }

            students[count].id = id;
            strcpy(students[count].name, name);
            students[count].age = age;
            students[count].gpa = gpa;
            count++;
        }
    }

    fclose(file);
    return count;
}

/**
 * Doc danh sach sinh vien tu file lop (VD: classA.txt).
 *
 * Dinh dang file: moi dong 1 sinh vien, cac truong phan tach bang dau phay
 *   id,name,age,gpa
 * Vi du: 1,Nguyen Van A,20,3.5
 *
 * @param filename  Ten file lop can doc (VD: "classA.txt").
 * @param students  Mang de luu ket qua.
 * @param maxSize   So phan tu toi da cua mang.
 * @return          So sinh vien doc duoc (0 neu file khong ton tai hoac loi).
 */
int loadClassFromFile(const char *filename, struct Student students[], int maxSize) {
    // Mo file o che do doc
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Khong the mo file '%s' de doc!\n", filename);
        return 0;
    }

    char line[256];
    int count = 0;

    // Doc tung dong den khi het file hoac day mang
    while (fgets(line, sizeof(line), file) != NULL && count < maxSize) {
        int id, age;
        float gpa;
        char name[50];

        // Parse dong theo dinh dang: id,name,age,gpa
        if (sscanf(line, "%d,%49[^,],%d,%f", &id, name, &age, &gpa) == 4) {
            students[count].id = id;
            strncpy(students[count].name, name, sizeof(students[count].name) - 1);
            students[count].name[sizeof(students[count].name) - 1] = '\0';
            students[count].age = age;
            students[count].gpa = gpa;
            count++;
        }
    }

    fclose(file);
    return count;
}

/**
 * Tim kiem sinh vien theo ID.
 *
 * @param students  Mang cac sinh vien.
 * @param n         So luong sinh vien trong mang.
 * @param id        Ma so sinh vien can tim.
 * @return          Con tro den Student neu tim thay,
 *                  NULL neu khong ton tai ID hoac ID khong hop le.
 */
struct Student* findStudentById(struct Student students[], int n, int id) {
    if (id <= 0) {
        return NULL; // ID am hoac bang 0 khong hop le
    }

    for (int i = 0; i < n; i++) {
        if (students[i].id == id) {
            return &students[i];
        }
    }

    return NULL; // Khong tim thay
}

// Sinh test case cho ham findStudentById
void test_findStudentById() {
    struct Student testStudents[3] = {
        {1, "Nguyen Van A", 20, 3.5f},
        {2, "Tran Thi B", 21, 3.8f},
        {3, "Le Van C", 19, 3.2f}
    };
    int n = 3;

    printf("\n=== TEST findStudentById ===\n");

    // 1. Test: ID ton tai
    int id_exist = 2;
    struct Student *s1 = findStudentById(testStudents, n, id_exist);
    printf("Test 1 - ID ton tai (%d): ", id_exist);
    if (s1 != NULL) {
        printf("PASSED (Tim thay %s, GPA %.2f)\n", s1->name, s1->gpa);
    } else {
        printf("FAILED (Khong tim thay)\n");
    }

    // 2. Test: ID khong ton tai
    int id_not_exist = 10;
    struct Student *s2 = findStudentById(testStudents, n, id_not_exist);
    printf("Test 2 - ID khong ton tai (%d): ", id_not_exist);
    if (s2 == NULL) {
        printf("PASSED (Khong tim thay, dung mong doi)\n");
    } else {
        printf("FAILED (Tim thay khong dung)\n");
    }

    // 3. Test: ID am
    int id_negative = -5;
    struct Student *s3 = findStudentById(testStudents, n, id_negative);
    printf("Test 3 - ID am (%d): ", id_negative);
    if (s3 == NULL) {
        printf("PASSED (ID am khong hop le)\n");
    } else {
        printf("FAILED (Khong nen tim thay)\n");
    }
}

/**
 * Them mot sinh vien moi vao mang.
 *
 * @param students  Mang sinh vien hien co.
 * @param n         So luong sinh vien hien tai.
 * @param maxSize   Suc chua toi da cua mang.
 * @param newStu    Sinh vien moi can them.
 * @return          So luong sinh vien moi sau khi them
 *                  (bang n neu khong them duoc vi day mang hoac trung ID).
 */
int addStudent(struct Student students[], int n, int maxSize, struct Student newStu) {
    // Kiem tra mang da day chua
    if (n >= maxSize) {
        printf("Khong the them, mang da day (max = %d).\n", maxSize);
        return n;
    }

    // Kiem tra trung ID
    for (int i = 0; i < n; i++) {
        if (students[i].id == newStu.id) {
            printf("Khong the them, ID %d da ton tai.\n", newStu.id);
            return n;
        }
    }

    // Them vao cuoi mang
    students[n] = newStu;
    return n + 1;
}

/**
 * Xoa sinh vien theo ID.
 *
 * @param students  Mang sinh vien hien co.
 * @param n         So luong sinh vien hien tai.
 * @param id        ID sinh vien can xoa.
 * @return          So luong sinh vien moi sau khi xoa
 *                  (bang n neu khong tim thay ID can xoa).
 */
int deleteStudentById(struct Student students[], int n, int id) {
    int index = -1;

    // Tim vi tri sinh vien co ID tuong ung
    for (int i = 0; i < n; i++) {
        if (students[i].id == id) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Khong tim thay sinh vien co ID %d de xoa.\n", id);
        return n; // Khong thay, so luong khong doi
    }

    // Don cac phan tu sau index len mot vi tri
    for (int i = index; i < n - 1; i++) {
        students[i] = students[i + 1];
    }

    return n - 1;
}
/**
 * Tinh GPA trung binh cua danh sach sinh vien.
 *
 * @param students  Mang cac sinh vien.
 * @param n         So luong sinh vien trong mang.
 * @return          GPA trung binh (0 neu danh sach rong hoac n <= 0).
 */
 float calcAverageGPA(struct Student students[], int n) {
    if (n <= 0) {
        return 0.0f;
    }

    float sum = 0.0f;
    for (int i = 0; i < n; i++) {
        sum += students[i].gpa;
    }
    return sum / n;
}

void test_calcAverageGPA_with_10_students() {
    struct Student students[10] = {
        {1, "S1", 20, 2.0f},
        {2, "S2", 21, 2.5f},
        {3, "S3", 19, 3.0f},
        {4, "S4", 20, 3.5f},
        {5, "S5", 22, 4.0f},
        {6, "S6", 21, 2.2f},
        {7, "S7", 20, 3.8f},
        {8, "S8", 19, 1.9f},
        {9, "S9", 23, 3.1f},
        {10, "S10", 18, 2.7f}
    };
    int n = 10;

    float avg = calcAverageGPA(students, n);
    printf("\n=== TEST calcAverageGPA - 10 sinh vien ===\n");
    printf("GPA trung binh tinh duoc: %.2f\n", avg);
    // (Neu muon, ban co the tu tinh tay ky vong va in ra de so sanh)
}

void test_calcAverageGPA_empty_list() {
    struct Student emptyStudents[1]; // kich thuoc mang khong quan trong, n = 0
    int n = 0;

    float avg = calcAverageGPA(emptyStudents, n);
    printf("\n=== TEST calcAverageGPA - danh sach rong ===\n");
    printf("GPA trung binh (mong doi 0.00): %.2f\n", avg);
}

// Test case: them sinh vien trung ID
void test_addStudent_duplicateId() {
    struct Student arr[5] = {
        {1, "A", 20, 3.0f},
        {2, "B", 21, 3.2f},
    };
    int n = 2;
    int maxSize = 5;

    struct Student newStu = {2, "C", 22, 3.5f}; // trung ID = 2

    printf("\n=== TEST addStudent - trung ID ===\n");
    int newN = addStudent(arr, n, maxSize, newStu);
    printf("So luong truoc khi them: %d, sau khi them: %d\n", n, newN);
    printStudentsBrief(arr, newN);
}

// Test case: xoa sinh vien khong ton tai
void test_deleteStudent_notExist() {
    struct Student arr[3] = {
        {1, "A", 20, 3.0f},
        {2, "B", 21, 3.2f},
        {3, "C", 22, 3.4f},
    };
    int n = 3;

    int idToDelete = 10; // khong ton tai
    printf("\n=== TEST deleteStudentById - ID khong ton tai ===\n");
    int newN = deleteStudentById(arr, n, idToDelete);
    printf("So luong truoc khi xoa: %d, sau khi xoa: %d\n", n, newN);
    printStudentsBrief(arr, newN);
}

/**
 * Sap xep mang sinh vien theo GPA tang dan (bubble sort).
 *
 * Bubble sort lap lai viec duyet mang, so sanh cac cap phan tu ke nhau
 * va hoan doi neu sai thu tu. Moi vong lap se day phan tu lon nhat con lai
 * ve cuoi mang. Do phuc tap O(n^2) va phu hop cho mang nho.
 */
void sortByGPA(struct Student students[], int n) {
    if (n <= 1) return;

    for (int i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            if (students[j].gpa > students[j + 1].gpa) {
                struct Student tmp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = tmp;
                swapped = 1;
            }
        }
        if (!swapped) break; // Da sap xep xong
    }
}

// In nhanh danh sach sinh vien (phuc vu test)
void printStudentsBrief(struct Student students[], int n) {
    for (int i = 0; i < n; i++) {
        printf("(%d, %s, GPA %.2f)%s", students[i].id, students[i].name, students[i].gpa,
               (i == n - 1) ? "" : " | ");
    }
    printf("\n");
}

// Test case: GPA bang nhau
void test_sortByGPA_equal() {
    struct Student arr[3] = {
        {1, "A", 20, 3.0f},
        {2, "B", 21, 3.0f},
        {3, "C", 22, 3.0f}
    };
    int n = 3;
    sortByGPA(arr, n);
    printf("\n=== TEST sortByGPA - GPA bang nhau ===\n");
    printStudentsBrief(arr, n); // Thu tu co the giu nguyen vi GPA bang nhau
}

// Test case: GPA da tang dan san
void test_sortByGPA_sorted() {
    struct Student arr[4] = {
        {1, "A", 20, 2.0f},
        {2, "B", 21, 2.5f},
        {3, "C", 22, 3.0f},
        {4, "D", 23, 3.5f}
    };
    int n = 4;
    sortByGPA(arr, n);
    printf("\n=== TEST sortByGPA - Da tang dan san ===\n");
    printStudentsBrief(arr, n);
}

// Test case: GPA ngau nhien
void test_sortByGPA_random() {
    struct Student arr[5] = {
        {1, "A", 20, 3.2f},
        {2, "B", 21, 2.4f},
        {3, "C", 22, 3.9f},
        {4, "D", 23, 1.8f},
        {5, "E", 19, 3.0f}
    };
    int n = 5;
    sortByGPA(arr, n);
    printf("\n=== TEST sortByGPA - GPA ngau nhien ===\n");
    printStudentsBrief(arr, n);
}

// Tao 10 sinh vien gia lap de test nhanh he thong
void seedDummyStudents(struct Student students[], int *n, int maxSize) {
    // Reset so luong
    *n = 0;
    if (maxSize < 10) return;

    struct Student demo[10] = {
        {1,  "Demo A", 20, 2.0f},
        {2,  "Demo B", 21, 2.5f},
        {3,  "Demo C", 19, 3.0f},
        {4,  "Demo D", 20, 3.5f},
        {5,  "Demo E", 22, 4.0f},
        {6,  "Demo F", 21, 1.8f},
        {7,  "Demo G", 20, 3.8f},
        {8,  "Demo H", 19, 2.9f},
        {9,  "Demo I", 23, 3.1f},
        {10, "Demo J", 18, 2.7f}
    };

    for (int i = 0; i < 10; i++) {
        students[i] = demo[i];
    }
    *n = 10;
}

// In menu chinh va cac chuc nang
void printMenu() {
    printf("\n===== STUDENT MANAGER MENU =====\n");
    printf("1. Nhap sinh vien moi (tu ban phim)\n");
    printf("2. In danh sach sinh vien hien tai\n");
    printf("3. Tim sinh vien theo ID\n");
    printf("4. Xoa sinh vien theo ID\n");
    printf("5. Sap xep danh sach theo GPA (tang dan)\n");
    printf("6. Tinh GPA trung binh cua danh sach hien tai\n");
    printf("7. Luu danh sach hien tai vao students.txt\n");
    printf("8. Doc du lieu tu file lop (classA.txt / classB.txt / classC.txt)\n");
    printf("9. Seed 10 sinh vien gia lap de test nhanh\n");
    printf("10. Chay tat ca cac test (find, GPA, sort, add/delete)\n");
    printf("0. Thoat chuong trinh\n");
    printf("Chon chuc nang: ");
}

// Chay toan bo cac test da viet san
void runAllTests() {
    // Test tim kiem theo ID
    test_findStudentById();
    // Test tinh GPA trung binh
    test_calcAverageGPA_with_10_students();
    test_calcAverageGPA_empty_list();
    // Test sap xep GPA
    test_sortByGPA_equal();
    test_sortByGPA_sorted();
    test_sortByGPA_random();
    // Test them/xoa
    test_addStudent_duplicateId();
    test_deleteStudent_notExist();
}

int main() {
    const int MAX_STUDENTS = 100;
    struct Student students[MAX_STUDENTS];   // Danh sach sinh vien trong bo nho
    struct Student classStudents[50];        // Tam thoi khi doc tu file lop
    int n = 0;                               // So luong sinh vien hien tai trong students
    char classFile[128];
    int choice;

    // Khoi tao danh sach rong ban dau
    n = 0;

    while (1) {
        printMenu();
        if (scanf("%d", &choice) != 1) {
            printf("Nhap lua chon khong hop le!\n");
            break;
        }

        if (choice == 0) {
            // Thoat chuong trinh
            printf("Dang thoat chuong trinh...\n");
            break;
        }

        switch (choice) {
        case 1: {
            // 1. Nhap sinh vien moi tu ban phim va them vao mang
            struct Student s;
            printf("\n=== THEM SINH VIEN MOI ===\n");
            printf("  ID: ");
            scanf("%d", &s.id);
            printf("  Ten: ");
            while (getchar() != '\n'); // xoa newline
            fgets(s.name, sizeof(s.name), stdin);
            s.name[strcspn(s.name, "\n")] = 0;
            printf("  Tuoi: ");
            scanf("%d", &s.age);
            printf("  GPA: ");
            scanf("%f", &s.gpa);

            int oldN = n;
            n = addStudent(students, n, MAX_STUDENTS, s);
            printf("So luong truoc khi them: %d, sau khi them: %d\n", oldN, n);
            break;
        }
        case 2:
            // 2. In danh sach sinh vien hien tai
            printf("\n=== DANH SACH SINH VIEN HIEN TAI ===\n");
            if (n == 0) {
                printf("Danh sach rong.\n");
            } else {
                printf("+----+------------------+-----+-------+\n");
                printf("| ID |      Name        | Age |  GPA  |\n");
                printf("+----+------------------+-----+-------+\n");
                for (int i = 0; i < n; i++) {
                    printf("| %-2d | %-16s | %-3d | %5.2f |\n",
                           students[i].id, students[i].name,
                           students[i].age, students[i].gpa);
                }
                printf("+----+------------------+-----+-------+\n");
            }
            break;
        case 3: {
            // 3. Tim sinh vien theo ID
            int id;
            printf("\nNhap ID can tim: ");
            scanf("%d", &id);
            struct Student *found = findStudentById(students, n, id);
            if (found) {
                printf("Tim thay: ID=%d, Ten=%s, Tuoi=%d, GPA=%.2f\n",
                       found->id, found->name, found->age, found->gpa);
            } else {
                printf("Khong tim thay sinh vien co ID %d.\n", id);
            }
            break;
        }
        case 4: {
            // 4. Xoa sinh vien theo ID
            int id;
            printf("\nNhap ID can xoa: ");
            scanf("%d", &id);
            int oldN = n;
            n = deleteStudentById(students, n, id);
            printf("So luong truoc khi xoa: %d, sau khi xoa: %d\n", oldN, n);
            break;
        }
        case 5:
            // 5. Sap xep danh sach theo GPA (tang dan)
            printf("\nSap xep danh sach theo GPA tang dan...\n");
            sortByGPA(students, n);
            printStudentsBrief(students, n);
            break;
        case 6: {
            // 6. Tinh GPA trung binh cua danh sach hien tai
            float avg = calcAverageGPA(students, n);
            printf("\nGPA trung binh cua danh sach hien tai: %.2f\n", avg);
            break;
        }
        case 7:
            // 7. Luu danh sach hien tai vao students.txt
            printf("\nDang luu danh sach vao students.txt...\n");
            saveToFile(students, n);
            break;
        case 8: {
            // 8. Doc du lieu tu file lop (classA.txt / classB.txt / classC.txt)
            printf("\nNhap ten file lop can doc (vi du: classA.txt): ");
            while (getchar() != '\n'); // Xoa ky tu newline con lai
            fgets(classFile, sizeof(classFile), stdin);
            classFile[strcspn(classFile, "\n")] = 0; // Loai bo newline

            int loaded = loadClassFromFile(classFile, classStudents, 50);
            if (loaded > 0) {
                printf("\n=== DU LIEU TU FILE %s ===\n", classFile);
                printStudentsBrief(classStudents, loaded);
                printf("GPA trung binh cua lop: %.2f\n",
                       calcAverageGPA(classStudents, loaded));
            } else {
                printf("Khong doc duoc du lieu tu file %s.\n", classFile);
            }
            break;
        }
        case 9:
            // 9. Seed 10 sinh vien gia lap vao danh sach chinh
            printf("\nDang seed 10 sinh vien gia lap...\n");
            seedDummyStudents(students, &n, MAX_STUDENTS);
            printStudentsBrief(students, n);
            break;
        case 10:
            // 10. Chay tat ca cac test da xay dung
            printf("\n=== CHAY TAT CA CAC TEST ===\n");
            runAllTests();
            break;
        default:
            printf("Lua chon khong hop le. Vui long thu lai.\n");
            break;
        }
    }

    return 0;
}
