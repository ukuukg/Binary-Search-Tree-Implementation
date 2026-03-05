#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* left;
    struct Node* right;
} Node;

Node* createNode(int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

Node* insert(Node* root, int value) {
    if (root == NULL) {
        return createNode(value);
    }

    if (value < root->data) {
        root->left = insert(root->left, value);
    } 
    else if (value > root->data) {
        root->right = insert(root->right, value);
    }

    return root;
}

Node* search(Node* root, int value) {
    if (root == NULL || root->data == value) {
        return root;
    }

    if (value < root->data) {
        return search(root->left, value);
    } else {
        return search(root->right, value);
    }
}

int inorder(Node* root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
        return 1;
    }else{
        return 0;
    }
}

int preorder(Node* root) {
    if (root != NULL) {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
        return 1;
    }else{
        return 0;
    }
}

int postorder(Node* root) {
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->data);
        return 1;
    }else{
        return 0;
    }
}

Node* findMin(Node* root) {
    if(root == NULL){
        return NULL;
    }
    while (root->left != NULL) {
        root = root->left;
    }
    return root;
}

Node* deleteNode(Node* root, int value) {
    if (root == NULL) return root;

    if (value < root->data) {
        root->left = deleteNode(root->left, value);
    }
    else if (value > root->data) {
        root->right = deleteNode(root->right, value);
    }
    else {
        if (root->left == NULL) {
            Node* temp = root->right;
            free(root);
            return temp;
        }
        else if (root->right == NULL) {
            Node* temp = root->left;
            free(root);
            return temp;
        }

        Node* temp = findMin(root->right);
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }

    return root;
}

Node * cleanTree(Node * root){
    if(root){
        cleanTree(root->left);
        cleanTree(root->right);
        free(root);
    }
    return NULL;
}

int main() {
    Node* root = NULL;
    int command, result;

    while(1){
        printf("Please type the command in number:\n1.insert 2.search 3.delete \n4.inorder traverse 5.preorder traverse 6.postorder traverse \n7.clean tree 8.exit\n");
        scanf("%d", &command);
        switch(command){
            case 1:
                printf("Please type the integer you want to insert:");
                int num_to_insert;
                scanf("%d",&num_to_insert);
                root = insert(root, num_to_insert);
                printf("\n\n");
            break;
            
            case 2:
            {
                printf("Please type the integer you want to search:");
                int num_to_search;
                scanf("%d",&num_to_search);
                Node * result = search(root, num_to_search);
                if(result == NULL){
                    printf("%d not found.", num_to_search);
                }else{
                    printf("%d found at %p.", num_to_search, result);
                }
                printf("\n\n");
            }
            break;
            
            case 3:
                printf("Please type the integer you want to delete:");
                int num_to_delete;
                scanf("%d",&num_to_delete);
                root = deleteNode(root, num_to_delete);
                printf("\n\n");
            break;
            
            case 4:
                result = inorder(root);
                if(!result){
                    printf("Tree is empty.");
                }
                printf("\n\n");
            break;
            
            case 5:
                result = preorder(root);
                if(!result){
                    printf("Tree is empty.");
                }
                printf("\n\n");
            break;
            
            case 6:
                result = postorder(root);
                if(!result){
                    printf("Tree is empty.");
                }
                printf("\n\n");
            break;
            
            case 7:
                root = cleanTree(root);
                printf("\n\n");
            break;
            
            case 8:
                root = cleanTree(root);
                return 0;
            break;
            
            default:
                printf("Sorry, no such command.\n\n");
            break;
            
        }
    }
}