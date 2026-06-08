#include<stdio.h>
#include<stdlib.h>

struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};

struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (!newNode) {
        printf("Bellek hatasi\n");
        exit(1);
    }
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

void printTreeDetailed(struct Node* root, const char* parentDirection) {
    if (root == NULL) return;

    printf("%s: %d\n", parentDirection, root->data);

    char leftDirection[100], rightDirection[100];
    snprintf(leftDirection, sizeof(leftDirection), "%d'in Sol Cocugu", root->data);
    snprintf(rightDirection, sizeof(rightDirection), "%d'in Sag Cocugu", root->data);

    printTreeDetailed(root->left, leftDirection);
    printTreeDetailed(root->right, rightDirection);
}

struct Node* findNodeWithSteps(struct Node* root, int value) {
    if (root == NULL) {
        return NULL;
    }

    printf("%d dugumu kontrol ediliyor...\n", root->data);

    if (root->data == value) {
        return root;
    }

    struct Node* foundNode = findNodeWithSteps(root->left, value);
    if (foundNode) return foundNode;

    return findNodeWithSteps(root->right, value);
}

void searchNode(struct Node* root) {
    int searchValue;
    printf("Bulmak istediginiz dugumun degerini giriniz: ");
    scanf("%d", &searchValue);

    struct Node* foundNode = findNodeWithSteps(root, searchValue);

    if (foundNode) {
        printf("\nDugum bulundu: %d\n", foundNode->data);
    } else {
        printf("\nDugum bulunamadi.\n");
    }
}

int main() {
    struct Node* root = createNode(1);

    root->left = createNode(2);
    root->right = createNode(3);

    root->left->left = createNode(4);
    root->left->right = createNode(5);
    root->right->left = createNode(6);
    root->right->right = createNode(7);

    root->left->left->left = createNode(8);
    root->left->left->right = createNode(9);
    root->left->right->left = createNode(10);
    root->left->right->right = createNode(11);

    root->right->left->left = createNode(12);
    root->right->left->right = createNode(13);
    root->right->right->left = createNode(14);
    root->right->right->right = createNode(15);

    printf("Agacin ilk hali:\n");
    printTreeDetailed(root, "Kok");

    char choice;
    do {
        printf("\nBir dugum aramak ister misiniz? (E/H): ");
        scanf(" %c", &choice);

        if (choice == 'E' || choice == 'e') {
            searchNode(root);
        }

    } while (choice == 'E' || choice == 'e');

    printf("\nProgram sonlandi.\n");
    return 0;
}
