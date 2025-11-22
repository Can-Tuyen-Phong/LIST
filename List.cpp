#include <iostream>
#include <string>
using namespace std;

struct SV {
    string Hoten;
    char Mssv[20];
    int Namsinh;
    float Gpa;
};

struct Node {
    SV data;
    Node* next;
};

struct List {
    Node* firstNode;
};


void KhoiTao(List* list) {
    list->firstNode = NULL;
}

void ThemDau(List* list, SV data) {
    Node* node = new Node;
    node->data = data;
    node->next = list->firstNode;
    list->firstNode = node;
}

int ChieuDai(List* list) {
    Node* node = list->firstNode;
    int i = 0;
    while (node != NULL) {
        i++;
        node = node->next;
    }
    return i;
}


int DemGPA(List* list) {
    int count = 0;
    Node* node = list->firstNode;
    while (node != NULL) {
        if (node->data.Gpa > 3.2)
            count++;
        node = node->next;
    }
    return count;
}


void InDSSV(List* list) {
    Node* node = list->firstNode;
    if (node == NULL) {
        cout << "Danh sach rong!\n";
        return;
    }

    while (node != NULL) {
        cout << node->data.Hoten << " - "
             << node->data.Mssv << " - "
             << node->data.Namsinh << " - "
             << node->data.Gpa << endl;
        node = node->next;
    }
}

void SapXep(List* list) {
    if (list->firstNode == NULL) return;

    for (Node* i = list->firstNode; i != NULL; i = i->next) {
        for (Node* j = i->next; j != NULL; j = j->next) {
            if (i->data.Gpa > j->data.Gpa) {
                SV temp = i->data;
                i->data = j->data;
                j->data = temp;
            }
        }
    }
}

void ChenTheoGPA(List* list, SV sv) {
    Node* newNode = new Node;
    newNode->data = sv;
    newNode->next = NULL;
    Node* InsertNode = list->firstNode;
    while (InsertNode->next != NULL && InsertNode->next->data.Gpa < sv.Gpa) {
        InsertNode = InsertNode->next;
    }
    newNode->next = InsertNode->next;
    InsertNode->next = newNode;
}


int main() {
    List list;
    KhoiTao(&list);
    SV sv1 = {"Nguyen Van A", "20230001", 2005, 2.2};
    SV sv2 = {"Tran Thi B", "20230002", 2005, 2.9};
    SV sv3 = {"Le Van C", "20230003", 2005, 3.8};
    ThemDau(&list, sv1);
    ThemDau(&list, sv2);        
    ThemDau(&list, sv3);
    InDSSV(&list);
    cout << "So luong sinh vien: " << ChieuDai(&list) << endl;
    cout << "So SV GPA > 3.2: " << DemGPA(&list) << endl;
    SapXep(&list);
    cout << "\nDanh sach sau khi sap xep theo GPA: \n";
    InDSSV(&list);
    SV sv4 = {"Pham Thi D", "20230004", 2005, 2.4};
    ChenTheoGPA(&list, sv4);
    cout << "\nDanh sach sau khi chen SV theo GPA: \n";
    InDSSV(&list);
    return 0;
}
