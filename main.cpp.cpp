#include <iostream>
using namespace std;

// Düðüm yapýsý (struct yerine class)
class Node {
public:
    int data;
    Node* next;
    Node* left;
    Node* right;

    Node(int value) : data(value), next(nullptr), left(nullptr), right(nullptr) {}
};

// Yýðýn (Stack) Sýnýfý
class Stack {
private:
    Node* top;
    int count;

public:
    Stack() : top(nullptr), count(0) {}

    void push(int value) {
        Node* newNode = new Node(value);
        newNode->next = top;
        top = newNode;
        count++;
        cout << value << " yigina eklendi." << endl;
    }

    void pop() {
        if (isEmpty()) {
            cout << "Yigin bos!" << endl;
            return;
        }
        Node* temp = top;
        top = top->next;
        cout << temp->data << " yigindan cikarildi." << endl;
        delete temp;
        count--;
    }

    void clear() {
        while (!isEmpty()) {
            pop();
        }
        cout << "Yigin temizlendi." << endl;
    }

    void display() {
        if (isEmpty()) {
            cout << "Yigin bos!" << endl;
            return;
        }
        cout << "Yigindaki elemanlar: ";
        Node* current = top;
        while (current != nullptr) {
            cout << current->data << " ";
            current = current->next;
        }
        cout << endl;
    }

    void size() {
        cout << "Yigindaki eleman sayisi: " << count << endl;
    }

    bool isEmpty() {
        return top == nullptr;
    }
};

// Kuyruk (Queue) Sýnýfý
class Queue {
private:
    Node* front;
    Node* rear;
    int count;

public:
    Queue() : front(nullptr), rear(nullptr), count(0) {}

    void enqueue(int value) {
        Node* newNode = new Node(value);
        if (isEmpty()) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
        count++;
        cout << value << " kuyruga eklendi." << endl;
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "Kuyruk bos!" << endl;
            return;
        }
        Node* temp = front;
        front = front->next;
        if (front == nullptr) {
            rear = nullptr;
        }
        cout << temp->data << " kuyruktan cikarildi." << endl;
        delete temp;
        count--;
    }

    void clear() {
        while (!isEmpty()) {
            dequeue();
        }
        cout << "Kuyruk temizlendi." << endl;
    }

    void display() {
        if (isEmpty()) {
            cout << "Kuyruk bos!" << endl;
            return;
        }
        cout << "Kuyruktaki elemanlar: ";
        Node* current = front;
        while (current != nullptr) {
            cout << current->data << " ";
            current = current->next;
        }
        cout << endl;
    }

    void size() {
        cout << "Kuyruktaki eleman sayisi: " << count << endl;
    }

    bool isEmpty() {
        return front == nullptr;
    }
};

// Tek Yönlü Baðlý Liste Sýnýfý
class LinkedList {
private:
    Node* head;
    int count;

public:
    LinkedList() : head(nullptr), count(0) {}

    void insertAtPosition(int value, int position) {
        if (position < 1 || position > count + 1) {
            cout << "Gecersiz pozisyon!" << endl;
            return;
        }

        Node* newNode = new Node(value);
        if (position == 1) {
            newNode->next = head;
            head = newNode;
        } else {
            Node* current = head;
            for (int i = 1; i < position - 1; i++) {
                current = current->next;
            }
            newNode->next = current->next;
            current->next = newNode;
        }
        count++;
        cout << value << " listeye " << position << ". pozisyona eklendi." << endl;
    }

    void insertAtEnd(int value) {
        Node* newNode = new Node(value);
        if (head == nullptr) {
            head = newNode;
        } else {
            Node* current = head;
            while (current->next != nullptr) {
                current = current->next;
            }
            current->next = newNode;
        }
        count++;
        cout << value << " listenin sonuna eklendi." << endl;
    }

    void removeFromPosition(int position) {
        if (position < 1 || position > count) {
            cout << "Gecersiz pozisyon!" << endl;
            return;
        }

        Node* temp;
        if (position == 1) {
            temp = head;
            head = head->next;
        } else {
            Node* current = head;
            for (int i = 1; i < position - 1; i++) {
                current = current->next;
            }
            temp = current->next;
            current->next = temp->next;
        }
        cout << temp->data << " listeden cikarildi." << endl;
        delete temp;
        count--;
    }

    void removeFromEnd() {
        if (head == nullptr) {
            cout << "Liste bos!" << endl;
            return;
        }

        if (head->next == nullptr) {
            cout << head->data << " listeden cikarildi." << endl;
            delete head;
            head = nullptr;
        } else {
            Node* current = head;
            while (current->next->next != nullptr) {
                current = current->next;
            }
            Node* temp = current->next;
            current->next = nullptr;
            cout << temp->data << " listeden cikarildi." << endl;
            delete temp;
        }
        count--;
    }

    void clear() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        count = 0;
        cout << "Liste temizlendi." << endl;
    }

    void display() {
        if (head == nullptr) {
            cout << "Liste bos!" << endl;
            return;
        }
        cout << "Listedeki elemanlar: ";
        Node* current = head;
        while (current != nullptr) {
            cout << current->data << " ";
            current = current->next;
        }
        cout << endl;
    }

    void size() {
        cout << "Listedeki eleman sayisi: " << count << endl;
    }
};

// Ýkili Aðaç (Binary Tree) Sýnýfý
class BinaryTree {
private:
    Node* root;
    int count;

    Node* insertRecursive(Node* node, int value) {
        if (node == nullptr) {
            return new Node(value);
        }

        if (value < node->data) {
            node->left = insertRecursive(node->left, value);
        } else if (value > node->data) {
            node->right = insertRecursive(node->right, value);
        }

        return node;
    }

    Node* findMin(Node* node) {
        while (node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    Node* deleteRecursive(Node* node, int value) {
        if (node == nullptr) {
            return nullptr;
        }

        if (value < node->data) {
            node->left = deleteRecursive(node->left, value);
        } else if (value > node->data) {
            node->right = deleteRecursive(node->right, value);
        } else {
            if (node->left == nullptr) {
                Node* temp = node->right;
                delete node;
                return temp;
            } else if (node->right == nullptr) {
                Node* temp = node->left;
                delete node;
                return temp;
            }

            Node* temp = findMin(node->right);
            node->data = temp->data;
            node->right = deleteRecursive(node->right, temp->data);
        }
        return node;
    }

    void inorderRecursive(Node* node) {
        if (node != nullptr) {
            inorderRecursive(node->left);
            cout << node->data << " ";
            inorderRecursive(node->right);
        }
    }

    void preorderRecursive(Node* node) {
        if (node != nullptr) {
            cout << node->data << " ";
            preorderRecursive(node->left);
            preorderRecursive(node->right);
        }
    }

    void postorderRecursive(Node* node) {
        if (node != nullptr) {
            postorderRecursive(node->left);
            postorderRecursive(node->right);
            cout << node->data << " ";
        }
    }

    void clearRecursive(Node* node) {
        if (node != nullptr) {
            clearRecursive(node->left);
            clearRecursive(node->right);
            delete node;
        }
    }

public:
    BinaryTree() : root(nullptr), count(0) {}

    void insert(int value) {
        root = insertRecursive(root, value);
        count++;
        cout << value << " agaca eklendi." << endl;
    }

    void remove(int value) {
        if (root == nullptr) {
            cout << "Agac bos!" << endl;
            return;
        }

        bool found = false;
        Node* current = root;
        while (current != nullptr) {
            if (value == current->data) {
                found = true;
                break;
            } else if (value < current->data) {
                current = current->left;
            } else {
                current = current->right;
            }
        }

        if (!found) {
            cout << value << " agacta bulunamadi!" << endl;
            return;
        }

        root = deleteRecursive(root, value);
        count--;
        cout << value << " agactan silindi." << endl;
    }

    void clear() {
        clearRecursive(root);
        root = nullptr;
        count = 0;
        cout << "Agac temizlendi." << endl;
    }

    void size() {
        cout << "Agactaki eleman sayisi: " << count << endl;
    }

    void inorder() {
        if (root == nullptr) {
            cout << "Agac bos!" << endl;
            return;
        }
        cout << "InOrder dolasim: ";
        inorderRecursive(root);
        cout << endl;
    }

    void preorder() {
        if (root == nullptr) {
            cout << "Agac bos!" << endl;
            return;
        }
        cout << "PreOrder dolasim: ";
        preorderRecursive(root);
        cout << endl;
    }

    void postorder() {
        if (root == nullptr) {
            cout << "Agac bos!" << endl;
            return;
        }
        cout << "PostOrder dolasim: ";
        postorderRecursive(root);
        cout << endl;
    }
};

// Menü fonksiyonlarý
void stackMenu() {
    Stack stack;
    int choice, value;

    do {
        cout << "\nYigin icin islem seciniz:\n";
        cout << "1- Yigina eleman ekle\n";
        cout << "2- Yigindan eleman cikar\n";
        cout << "3- Yigini temizle\n";
        cout << "4- Yigindaki elemanlari goster\n";
        cout << "5- Yigindaki eleman sayisini goster\n";
        cout << "6- Ana menuye geri don\n";
        cout << "Seciminiz: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Eklenecek eleman: ";
                cin >> value;
                stack.push(value);
                break;
            case 2:
                stack.pop();
                break;
            case 3:
                stack.clear();
                break;
            case 4:
                stack.display();
                break;
            case 5:
                stack.size();
                break;
            case 6:
                cout << "Ana menuye donuluyor...\n";
                break;
            default:
                cout << "Gecersiz secim!\n";
        }
    } while (choice != 6);
}

void queueMenu() {
    Queue queue;
    int choice, value;

    do {
        cout << "\nKuyruk icin islem seciniz:\n";
        cout << "1- Kuyruga eleman ekle\n";
        cout << "2- Kuyruktan eleman cikar\n";
        cout << "3- Kuyrugu temizle\n";
        cout << "4- Kuyruktaki elemanlari goster\n";
        cout << "5- Kuyruktaki eleman sayisini goster\n";
        cout << "6- Ana menuye geri don\n";
        cout << "Seciminiz: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Eklenecek eleman: ";
                cin >> value;
                queue.enqueue(value);
                break;
            case 2:
                queue.dequeue();
                break;
            case 3:
                queue.clear();
                break;
            case 4:
                queue.display();
                break;
            case 5:
                queue.size();
                break;
            case 6:
                cout << "Ana menuye donuluyor...\n";
                break;
            default:
                cout << "Gecersiz secim!\n";
        }
    } while (choice != 6);
}

void linkedListMenu() {
    LinkedList list;
    int mainChoice, subChoice, value, position;

    do {
        cout << "\nBagli Liste icin islem seciniz:\n";
        cout << "1- Listeye eleman ekle\n";
        cout << "2- Listeden eleman cikar\n";
        cout << "3- Listeyi temizle\n";
        cout << "4- Listedeki elemanlari goster\n";
        cout << "5- Listedeki eleman sayisini goster\n";
        cout << "6- Ana menuye geri don\n";
        cout << "Seciminiz: ";
        cin >> mainChoice;

        switch (mainChoice) {
            case 1:
                do {
                    cout << "\nEkleme turunu seciniz:\n";
                    cout << "1- Araya eleman ekle\n";
                    cout << "2- Sona eleman ekle\n";
                    cout << "3- Liste islemlerine geri don\n";
                    cout << "Seciminiz: ";
                    cin >> subChoice;

                    if (subChoice == 1) {
                        cout << "Eklenecek eleman: ";
                        cin >> value;
                        cout << "Pozisyon: ";
                        cin >> position;
                        list.insertAtPosition(value, position);
                    } else if (subChoice == 2) {
                        cout << "Eklenecek eleman: ";
                        cin >> value;
                        list.insertAtEnd(value);
                    } else if (subChoice != 3) {
                        cout << "Gecersiz secim!\n";
                    }
                } while (subChoice != 3);
                break;
            case 2:
                do {
                    cout << "\nCikarma turunu seciniz:\n";
                    cout << "1- Aradan eleman cikar\n";
                    cout << "2- Sondan eleman cikar\n";
                    cout << "3- Liste islemlerine geri don\n";
                    cout << "Seciminiz: ";
                    cin >> subChoice;

                    if (subChoice == 1) {
                        cout << "Pozisyon: ";
                        cin >> position;
                        list.removeFromPosition(position);
                    } else if (subChoice == 2) {
                        list.removeFromEnd();
                    } else if (subChoice != 3) {
                        cout << "Gecersiz secim!\n";
                    }
                } while (subChoice != 3);
                break;
            case 3:
                list.clear();
                break;
            case 4:
                list.display();
                break;
            case 5:
                list.size();
                break;
            case 6:
                cout << "Ana menuye donuluyor...\n";
                break;
            default:
                cout << "Gecersiz secim!\n";
        }
    } while (mainChoice != 6);
}

void binaryTreeMenu() {
    BinaryTree tree;
    int choice, value;

    do {
        cout << "\nIkili Agac icin islem seciniz:\n";
        cout << "1- Agaca eleman ekle\n";
        cout << "2- Agactan eleman sil\n";
        cout << "3- Agaci temizle\n";
        cout << "4- Agactaki eleman sayisini goster\n";
        cout << "5- Agaci InOrder dolasarak elemanlari goster\n";
        cout << "6- Agaci PreOrder dolasarak elemanlari goster\n";
        cout << "7- Agaci PostOrder dolasarak elemanlari goster\n";
        cout << "8- Ana menuye geri don\n";
        cout << "Seciminiz: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Eklenecek eleman: ";
                cin >> value;
                tree.insert(value);
                break;
            case 2:
                cout << "Silinecek eleman: ";
                cin >> value;
                tree.remove(value);
                break;
            case 3:
                tree.clear();
                break;
            case 4:
                tree.size();
                break;
            case 5:
                tree.inorder();
                break;
            case 6:
                tree.preorder();
                break;
            case 7:
                tree.postorder();
                break;
            case 8:
                cout << "Ana menuye donuluyor...\n";
                break;
            default:
                cout << "Gecersiz secim!\n";
        }
    } while (choice != 8);
}

int main() {
    int choice;

    do {
        cout << "\nYapmak istediginiz uygulamayi seciniz:\n";
        cout << "1- Yigin Uygulamasi\n";
        cout << "2- Kuyruk Uygulamasi\n";
        cout << "3- Tek Yonlu Bagli Liste Uygulamasi\n";
        cout << "4- Ikili Agac Uygulamasi\n";
        cout << "5- Programdan Cikis\n";
        cout << "Seciminiz: ";
        cin >> choice;

        switch (choice) {
            case 1:
                stackMenu();
                break;
            case 2:
                queueMenu();
                break;
            case 3:
                linkedListMenu();
                break;
            case 4:
                binaryTreeMenu();
                break;
            case 5:
                cout << "Program sonlandiriliyor...\n";
                break;
            default:
                cout << "Gecersiz secim!\n";
        }
    } while (choice != 5);

    return 0;
}
