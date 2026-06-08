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

struct Node* findNode(struct Node* root, int value) {
    if (root == NULL) return NULL;
    if (root->data == value) return root;

    struct Node* foundNode = findNode(root->left, value);
    if (foundNode) return foundNode;

    return findNode(root->right, value);
}

void addChildNode(struct Node* root) {
    int parentValue, childValue;
    char side;

    printf("Yeni cocuk eklemek istediginiz ebeveyn dugumun degerini giriniz: ");
    scanf("%d", &parentValue);

    struct Node* parentNode = findNode(root, parentValue);

    if (!parentNode) {
        printf("Ebeveyn dugum bulunamadi.\n");
        return;
    }

    printf("Eklemek istediginiz cocugun degerini giriniz: ");
    scanf("%d", &childValue);

    printf("Cocugu hangi tarafa eklemek istiyorsunuz? (L/Sol, R/Sag): ");
    scanf(" %c", &side);

    if (side == 'L' || side == 'l') {
        if (parentNode->left == NULL) {
            parentNode->left = createNode(childValue);
            printf("Cocuk basariyla sol tarafa eklendi.\n");
        } else {
            printf("Ebeveyn dugumun zaten bir sol cocugu var.\n");
        }
    } else if (side == 'R' || side == 'r') {
        if (parentNode->right == NULL) {
            parentNode->right = createNode(childValue);
            printf("Cocuk basariyla sag tarafa eklendi.\n");
        } else {
            printf("Ebeveyn dugumun zaten bir sag cocugu var.\n");
        }
    } else {
        printf("Gecersiz secim. Lutfen sadece 'L' veya 'R' giriniz.\n");
    }
}

void removeNode(struct Node** root, int value) {
    if (*root == NULL) {
        printf("Agac bos, silme islemi yapilamaz.\n");
        return;
    }

    struct Node* parent = NULL;
    struct Node* current = *root;
    struct Node** childPtr = root;

    while (current != NULL && current->data != value) {
        if (current->left && current->left->data == value) {
            parent = current;
            childPtr = &current->left;
            current = current->left;
            break;
        } else if (current->right && current->right->data == value) {
            parent = current;
            childPtr = &current->right;
            current = current->right;
            break;
        } else {
            current = current->left ? current->left : current->right;
        }
    }

    if (current == NULL) {
        printf("Silmek istediginiz dugum bulunamadi.\n");
        return;
    }

    if (current->left == NULL && current->right == NULL) {
        *childPtr = NULL;
    } else if (current->left != NULL && current->right == NULL) {
        *childPtr = current->left;
    } else if (current->left == NULL && current->right != NULL) {
        *childPtr = current->right;
    } else {
        struct Node* minNode = current->right;
        struct Node* minParent = current;

        while (minNode->left != NULL) {
            minParent = minNode;
            minNode = minNode->left;
        }

        current->data = minNode->data;

        if (minParent->left == minNode) {
            minParent->left = minNode->right;
        } else {
            minParent->right = minNode->right;
        }

        current = minNode;
    }

    free(current);
    printf("Dugum basariyla silindi.\n");
}

int main() {
    struct Node* root = createNode(1);

    root->left = createNode(2);
    root->right = createNode(3);

    root->left->left = createNode(4);
    root->left->right = createNode(5);

    root->right->left = createNode(6);
    root->right->right = createNode(7);

    printf("Agacin ilk hali:\n");
    printTreeDetailed(root, "Kok");

    char choice;
    do {
        printf("\nAgaca yeni cocuk eklemek ister misiniz? (E/H): ");
        scanf(" %c", &choice);

        if (choice == 'E' || choice == 'e') {
            addChildNode(root);
            printf("\nGuncellenmis agac:\n");
            printTreeDetailed(root, "Kok");
        }

    } while (choice == 'E' || choice == 'e');

    do {
        printf("\nAgactan dugum silmek ister misiniz? (E/H): ");
        scanf(" %c", &choice);

        if (choice == 'E' || choice == 'e') {
            int deleteValue;
            printf("Silmek istediginiz dugumun degerini giriniz: ");
            scanf("%d", &deleteValue);

            removeNode(&root, deleteValue);
            printf("\nGuncellenmis agac:\n");
            printTreeDetailed(root, "Kok");
        }

    } while (choice == 'E' || choice == 'e');

    printf("\nAgacin son hali: \n");
    printTreeDetailed(root, "Kok");

    return 0;
} 
