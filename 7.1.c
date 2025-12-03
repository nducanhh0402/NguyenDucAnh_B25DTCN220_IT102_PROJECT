#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>

#define MAX_MATERIALS 100
#define MAX_TRANSACTIONS 100

// Cau truc du lieu cho mat hang
typedef struct {
    char productId[20]; // Ma hang hoa
    char name[50];      // Ten hang hoa
    int qty;            // So luong ton kho
    char unit[20];      // Don vi tinh
    int status;         // Trang thai ( Mac dinh = 1)
} Material;
int currentCount = 0;
Material materials[MAX_MATERIALS];

typedef struct {
    char productId[20];  // Ma hang hoa
    int qtyChange;       // So luong thay doi
    int newQty;          // So luong sau khi thay doi
    char type[10];       // "Nhap" hoac "Xuat"
} Transaction;

Transaction transactionHistoryList[MAX_TRANSACTIONS];
int transactionCount = 0;

void clearBuffer();
int findMaterialIndex(char *id);
void createMaterial();// Case 1
void updateMaterial();// Case 2
void manageStatus(); // Case 3
void searchMaterial(); // Case 4
void listMaterialsPaged(); // Case 5
void sortMaterials(); // Case 6
void manageTransactions(); //Case 7
void transactionHistory(); // Case 8

// Ham xoa man hinh (chuyen sang trang moi)
void clearScreen() {
#ifdef _WIN32
    system("cls");    // Windows
#else
    system("clear");  // Linux, MacOS
#endif
}

int main() {
	
    loadSampleData();  // <== Nap du lieu mau
    while (1) {
        printf("\n+====== MENU QUAN LY HANG HOA ======+\n");
        printf("|1. Them mat hang moi               |\n");
        printf("|2. Cap nhat thong tin              |\n");
        printf("|3. Quan ly trang thai (Khoa/Xoa)   |\n");
        printf("|4. Tra cuu (Tim kiem)              |\n");
        printf("|5. Danh sach                       |\n");
        printf("|6. Sap xep danh sach               |\n");
        printf("|7. Giao dich xuat/nhap             |\n");
        printf("|8. Lich su giao dich               |\n");
        printf("|0. Thoat                           |\n");
        printf("+===================================+\n");

        int choice = inputInt("Nhap lua chon: ");

        switch (choice) {
            case 1: clearScreen();createMaterial(); break;
            case 2: clearScreen();updateMaterial(); break;
            case 3: clearScreen();manageStatus(); break;
            case 4: clearScreen();searchMaterial(); break;
            case 5: clearScreen();listMaterialsPaged(); break;
            case 6: clearScreen();sortMaterials(); break;
            case 7: clearScreen();manageTransactions(); break;
            case 8: clearScreen();transactionHistory(); break;
            case 0:
                printf("Thoat chuong trinh.\n");
                return 0;
            default:
                printf("Lua chon khong hop le!\n");
        }
    }
}
// Ham tien ich.
//Nhap chuoi co kiem tra rong
void inputString(char *prompt, char *output, int maxLen) {
    while (1) {
        printf("%s", prompt);
        fgets(output, maxLen, stdin);
        // Xoa ky tu '\n' o cuoi chuoi neu co
        output[strcspn(output, "\n")] = 0; 

        if (strlen(output) == 0) {
            printf("Loi: Khong duoc de trong. Vui long nhap lai!\n");
            continue;
        }
        return;
    }
}

// Nhap so nguyen va kiem tra ky tu khong hop le
int inputInt(char *prompt) {
    char buffer[50];
    char *endptr;
    long value;

    while (1) {
        printf("%s", prompt);
        fgets(buffer, sizeof(buffer), stdin);

        buffer[strcspn(buffer, "\n")] = 0; // xoa newline

        if (strlen(buffer) == 0) {
            printf("Loi: Khong duoc de trong.\n");
            continue;
        }
        

        value = strtol(buffer, &endptr, 10);

        if (*endptr != '\0') {
            printf("Loi: Chi duoc nhap so nguyen!\n");
            continue;
        }

        return (int)value;
    }
}

// Tìm hàng hóa theo id
int findMaterialIndex(char *id) {
    for (int i = 0; i < currentCount; i++) {
        if (strcmp(materials[i].productId, id) == 0) {
            return i;
        }
    }
    return -1;
}


// CHUC NANG CHINH

void createMaterial() {
    if (currentCount >= MAX_MATERIALS) {
        printf("Danh sach day. Khong the them moi!\n");
        return;
    }

    Material newItem;
    printf("\n--- THEM MAT HANG MOI ---\n");

    while (1) {
        inputString("Nhap ma hang hoa: ", newItem.productId, sizeof(newItem.productId));
        if (findMaterialIndex(newItem.productId) != -1) {
            printf("Loi: Ma hang da ton tai!\n");
            continue;
        }
        break;
    }

    inputString("Nhap ten hang hoa: ", newItem.name, sizeof(newItem.name));

    while (1) {
        newItem.qty = inputInt("Nhap so luong (>=0): ");
        if (newItem.qty < 0) {
            printf("So luong phai (>= 0)!\n");
        } else break;
    }

    inputString("Nhap don vi tinh: ", newItem.unit, sizeof(newItem.unit));

    newItem.status = 1;

    materials[currentCount++] = newItem;

    printf(">>> Them moi thanh cong!\n");
}


void updateMaterial() {
    char id[20];
    printf("\n--- CAP NHAT THONG TIN ---\n");

    inputString("Nhap Ma hang can cap nhat: ", id, sizeof(id));

    int index = findMaterialIndex(id);
    if (index == -1) {
        printf("Khong tim thay ma hang!\n");
        return;
    }

    Material *m = &materials[index];

    inputString("Nhap Ten moi: ", m->name, sizeof(m->name));

    while (1) {
        m->qty = inputInt("Nhap So luong moi (>=0): ");
        if (m->qty < 0) printf("Loi: So luong phai >= 0.\n");
        else break;
    }

    inputString("Nhap Don vi moi: ", m->unit, sizeof(m->unit));

    printf(">>> Cap nhat thanh cong!\n");
}


void manageStatus() {
    char id[20];
    printf("\n--- QUAN LY TRANG THAI (Khoa/Hoat dong) ---\n");

    inputString("Nhap Ma hang: ", id, sizeof(id));
    int index = findMaterialIndex(id);

    if (index == -1) {
        printf("Khong tim thay ma hang!\n");
        return;
    }

    materials[index].status = !materials[index].status;

    printf(">>> Trang thai moi: %s\n",
           materials[index].status ? "Hoat dong" : "Khoa");
}

void searchMaterial() {
    printf("\n--- TRA CUU HANG HOA ---\n");
    printf("1. Tim theo Ma hang hoa\n");
    printf("2. Tim theo Ten\n");

    int choice = inputInt("Nhap lua chon: ");

    if (choice == 1) {
        char id[20];
        inputString("Nhap Ma hang: ", id, sizeof(id));

        int index = findMaterialIndex(id);

        if (index == -1) {
            printf("Khong tim thay ma hang!\n");
        } else {
            Material m = materials[index];
            printf("\nMa: %s\nTen: %s\nSo luong: %d don vi %s\nTrang thai: %s\n",
                   m.productId, m.name, m.qty, m.unit,
                   m.status ? "Hoat dong" : "Khoa");
        }

    } else if (choice == 2) {
        char nameSearch[50];
        inputString("Nhap Ten hang: ", nameSearch, sizeof(nameSearch));

        bool found = false;
        for (int i = 0; i < currentCount; i++) {
            if (strstr(materials[i].name, nameSearch)) {
                Material m = materials[i];
                printf("\nMa: %s\nTen: %s\nSo luong: %d %s\nTrang thai: %s\n",
                       m.productId, m.name, m.qty, m.unit,
                       m.status ? "Hoat dong" : "Khoa");
                found = true;
            }
        }

        if (!found) printf("Khong tim thay hang theo ten!\n");
    }
    else {
        printf("Lua chon khong hop le!\n");
    }
}


void listMaterialsPaged() {
    if (currentCount == 0) {
        printf("\nDanh sach rong!\n");
        return;
    }

    int pageSize = inputInt("Nhap so luong san pham trong 1 trang: ");
    if (pageSize <= 0) {
        printf("So luong phai > 0!\n");
        return;
    }

    int totalPages = (currentCount + pageSize - 1) / pageSize;
    int currentPage = 1;

    while (1) {
        int start = (currentPage - 1) * pageSize;
        int end = start + pageSize;
        if (end > currentCount) end = currentCount;

        system("cls"); // Xoa man hinh (Windows). Neu linux: dung system("clear")

        printf("\n=================================================================\n");
        printf("                 DANH SACH SAN PHAM - TRANG %d/%d\n", currentPage, totalPages);
        printf("=================================================================\n");
        printf(" STT |   MA HANG   |        TEN        |  SL  |  DON VI  | TRANG THAI\n");
        printf("-----------------------------------------------------------------\n");

        for (int i = start; i < end; i++) {
            Material m = materials[i];
            printf(" %3d | %-10s | %-16s | %4d | %-8s | %s\n",
                   i + 1,
                   m.productId,
                   m.name,
                   m.qty,
                   m.unit,
                   m.status ? "Hoat dong" : "Khoa");
        }

        printf("-----------------------------------------------------------------\n");
        printf("Tong so san pham: %d\n", currentCount);
        printf("[N] Tiep | [P] Lui | [G] Den trang | [0] Thoat\n");
        printf("Nhap lua chon: ");

        char choice;
        scanf(" %c", &choice);
        getchar();

        if (choice == 'n' || choice == 'N') {
            if (currentPage < totalPages) currentPage++;
            else printf(">>> Ban dang o trang cuoi!\n");

        } else if (choice == 'p' || choice == 'P') {
            if (currentPage > 1) currentPage--;
            else printf(">>> Ban dang o trang dau!\n");

        } else if (choice == 'g' || choice == 'G') {
            int goPage = inputInt("Nhap trang muon den: ");
            if (goPage >= 1 && goPage <= totalPages) currentPage = goPage;
            else printf(">>> Trang khong hop le!\n");

        } else if (choice == '0') {
            printf(">>> Thoat phan trang...\n");
            break;

        } else {
            printf(">>> Lua chon khong hop le!\n");
        }
    }
}

void sortMaterials() {
    int choice = inputInt("\nChon cach sap xep:\n1. Theo Ten (A-Z )\n2. Theo So luong (Tang dan)\nNhap lua chon: ");

    if (choice == 1) {
        // Sap xep theo tên (A -> Z)
        for (int i = 0; i < currentCount - 1; i++) {
            for (int j = i + 1; j < currentCount; j++) {
                if (strcmp(materials[i].name, materials[j].name) > 0) {
                    Material tmp = materials[i];
                    materials[i] = materials[j];
                    materials[j] = tmp;
                }
            }
        }
        printf(">>> Sap xep theo Ten ( A-Z) thanh cong!\n");

    } else if (choice == 2) {
        // Sap xep theo so luong tang dan (small den large)
        for (int i = 0; i < currentCount - 1; i++) {
            for (int j = i + 1; j < currentCount; j++) {
                if (materials[i].qty > materials[j].qty) { 
                    Material tmp = materials[i];
                    materials[i] = materials[j];
                    materials[j] = tmp;
                }
            }
        }
        printf(">>> Sap xep theo So luong (Tang dan) thanh cong!\n");

    } else {
        printf("Lua chon khong hop le!\n");
        return;
    }

    printf("\n--- DANH SACH MAT HANG SAU KHI SAP XEP ---\n");
    listMaterialsPaged();
}

void manageTransactions() {
    char id[20];
    printf("\n--- GIAO DICH NHAP/XUAT ---\n");

    inputString("Nhap Ma hang: ", id, sizeof(id));
    int index = findMaterialIndex(id);

    if (index == -1) {
        printf("Khong tim thay ma hang!\n");
        return;
    }

    int qtyChange = inputInt("Nhap so luong (+Nhap / -Xuat): ");

    if (materials[index].qty + qtyChange < 0) {
        printf("Loi: Khong du so luong de xuat!\n");
        return;
    }

    materials[index].qty += qtyChange;

    // Luu giao dich
    Transaction newTransaction;
    strcpy(newTransaction.productId, id);
    newTransaction.qtyChange = qtyChange;
    newTransaction.newQty = materials[index].qty;
    strcpy(newTransaction.type, qtyChange > 0 ? "Nhap" : "Xuat");

    transactionHistoryList[transactionCount++] = newTransaction;

    printf(">>> Giao dich thanh cong! So luong moi: %d\n", materials[index].qty);
}

// Lich su giao dich
void transactionHistory() {
    printf("\n--- LICH SU GIAO DICH  ---\n");

    if (transactionCount == 0) {
        printf("Khong co giao dich nao!\n");
        return;
    }

    printf("STT | Ma hang | Loai giao dich | So luong thay doi | So luong moi\n");
    printf("---------------------------------------------------------------\n");

    for (int i = 0; i < transactionCount; i++) {
        Transaction t = transactionHistoryList[i];
        printf("%3d | %-10s | %-13s | %17d | %12d\n",
               i + 1, t.productId, t.type, t.qtyChange, t.newQty);
    }

    printf("---------------------------------------------------------------\n");
}
void loadSampleData() {
    Material sample[] = {
        {"SP001", "Keo", 120, "goi", 1},
        {"SP002", "Sua Hop", 50, "hop", 1},
        {"SP003", "Banh Mi", 200, "cai", 1},
        {"SP004", "Nuoc Ngot", 75, "chai", 1},
        {"SP005", "Mi Goi", 300, "goi", 1}
    };

    int sampleCount = sizeof(sample) / sizeof(sample[0]);

    for (int i = 0; i < sampleCount; i++) {
        materials[currentCount++] = sample[i];
    }
}



