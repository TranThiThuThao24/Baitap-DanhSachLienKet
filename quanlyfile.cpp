#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

// 1. Khai báo cấu trúc của mỗi File (Node)
struct FileNode {
    string fileName;
    double fileSize;   // Đơn vị: GB
    long long timestamp; // Thời gian (số càng lớn là càng mới)
    FileNode* next;
};

// Hàm tạo một file mới
FileNode* createNode(string name, double size, long long time) {
    FileNode* newNode = new FileNode();
    newNode->fileName = name;
    newNode->fileSize = size;
    newNode->timestamp = time;
    newNode->next = NULL;
    return newNode;
}

// 2. Hàm chèn file (Luôn giữ danh sách sắp xếp theo thời gian giảm dần)
void insertFile(FileNode* &head, string name, double size, long long time) {
    FileNode* newNode = createNode(name, size, time);
    if (head == NULL || newNode->timestamp > head->timestamp) {
        newNode->next = head;
        head = newNode;
    } else {
        FileNode* current = head;
        while (current->next != NULL && current->next->timestamp > newNode->timestamp) {
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
    }
    cout << "Da them file: " << name << endl;
}

// 3. Hàm tính tổng kích thước các file
double calculateTotalSize(FileNode* head) {
    double total = 0;
    FileNode* temp = head;
    while (temp != NULL) {
        total += temp->fileSize;
        temp = temp->next;
    }
    return total;
}

// 4. Hàm loại bỏ các file nhỏ nhất để vừa USB 32GB
void optimizeForUSB(FileNode* &head) {
    double totalSize = calculateTotalSize(head);
    if (totalSize <= 32.0) {
        cout << "Tong dung luong hien tai (" << totalSize << "GB) da vua USB 32GB." << endl;
        return;
    }

    cout << "Tong dung luong (" << totalSize << "GB) vuot qua 32GB. Dang xoa file nho nhat..." << endl;

    while (calculateTotalSize(head) > 32.0 && head != NULL) {
        // Tìm file có dung lượng nhỏ nhất
        FileNode *minNode = head, *minPrev = NULL, *curr = head, *prev = NULL;
        while (curr != NULL) {
            if (curr->fileSize < minNode->fileSize) {
                minNode = curr;
                minPrev = prev;
            }
            prev = curr;
            curr = curr->next;
        }

        // Xóa file nhỏ nhất tìm được
        cout << "Xoa file: " << minNode->fileName << " (" << minNode->fileSize << "GB)" << endl;
        if (minPrev == NULL) head = head->next;
        else minPrev->next = minNode->next;
        delete minNode;
    }
    cout << "Sau khi xoa, tong dung luong con lai: " << calculateTotalSize(head) << "GB" << endl;
}

// Hàm in danh sách file hiện có
void printList(FileNode* head) {
    cout << "--- DANH SACH FILE ---" << endl;
    FileNode* temp = head;
    while (temp != NULL) {
        cout << "- " << temp->fileName << " | Size: " << temp->fileSize << "GB | Time: " << temp->timestamp << endl;
        temp = temp->next;
    }
    cout << "----------------------" << endl;
}

int main() {
    FileNode* myFolder = NULL;

    // Giả lập thêm file vào thư mục (Tên, Dung lượng GB, Thời gian)
    insertFile(myFolder, "BaoCao.docx", 5.0, 1680000001);
    insertFile(myFolder, "Video_Lop.mp4", 20.0, 1680000005);
    insertFile(myFolder, "Anh_Dep.jpg", 2.0, 1680000003);
    insertFile(myFolder, "Game_Nang.iso", 15.0, 1680000002);

    printList(myFolder);
    
    // Thực hiện yêu cầu tối ưu cho USB 32GB
    optimizeForUSB(myFolder);
    
    printList(myFolder);

    return 0;
}