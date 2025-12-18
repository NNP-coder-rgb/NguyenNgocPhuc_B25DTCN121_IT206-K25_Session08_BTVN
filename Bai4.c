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

int main() {
    struct Student students[5];
    int n;
    
    // Nhập số lượng sinh viên
    printf("Nhap so luong sinh vien (toi da 5): ");
    scanf("%d", &n);
    
    // Kiểm tra số lượng hợp lệ
    if (n < 1 || n > 5) {
        printf("So luong sinh vien phai tu 1 den 5!\n");
        return 1;
    }
    
    // Nhập thông tin từng sinh viên
    printf("\n=== NHAP THONG TIN SINH VIEN ===\n");
    for (int i = 0; i < n; i++) {
        printf("\nSinh vien %d:\n", i + 1);
        
        printf("  ID: ");
        scanf("%d", &students[i].id);
        
        printf("  Ten: ");
        while (getchar() != '\n'); // Xóa buffer input
        fgets(students[i].name, sizeof(students[i].name), stdin);
        // Xóa ký tự xuống dòng ở cuối tên
        students[i].name[strcspn(students[i].name, "\n")] = 0;
        
        printf("  Tuoi: ");
        scanf("%d", &students[i].age);
        
        printf("  GPA: ");
        scanf("%f", &students[i].gpa);
    }
    
    // In tiêu đề bảng
    printf("\n\n=== DANH SACH SINH VIEN ===\n");
    printf("+----+------------------+-----+-------+\n");
    printf("| ID |      Name        | Age |  GPA  |\n");
    printf("+----+------------------+-----+-------+\n");
    
    // In thông tin từng sinh viên
    for (int i = 0; i < n; i++) {
        printf("| %-2d | %-16s | %-3d | %5.2f |\n", 
               students[i].id, 
               students[i].name, 
               students[i].age, 
               students[i].gpa);
    }
    
    // In dòng kết thúc bảng
    printf("+----+------------------+-----+-------+\n");
    printf("\n");
    
    // Lưu danh sách vào file
    saveToFile(students, n);

    // Ví dụ: đọc lại từ file (nếu muốn kiểm tra)
    // int loaded = loadFromFile(students, 5);
    // printf("Da doc %d sinh vien tu file.\n", loaded);
    
    return 0;
}
