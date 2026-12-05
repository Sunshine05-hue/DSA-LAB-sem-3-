#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node* prev;
    struct node* next;
};

struct node* head = NULL;

void insert_begining(int data);
void insert_end(int data);
void insert_middle(int data, int position);
void deletion_beginning();
void delete_middle(int position);
void delete_end();
void search(int key);
void display();
int get_length();

void insert_begining(int data) {
    struct node* new_node = (struct node*) malloc(sizeof(struct node));
    if (new_node == NULL) {
        printf("Memory is not allocated.\n");
        return;
    }
    new_node->data = data;
    new_node->prev = NULL;
    
    if (head == NULL) {
        new_node->next = NULL;
        head = new_node;
        return;
    }
    
    new_node->next = head;
    head->prev = new_node;
    head = new_node;
}

void insert_end(int data) {
    struct node* new_node = (struct node*) malloc(sizeof(struct node));
    if (new_node == NULL) {
        printf("Memory is not allocated.\n");
        return;
    }
    new_node->data = data;
    new_node->next = NULL;
    
    if (head == NULL) {
        new_node->prev = NULL;
        head = new_node;
        return;  
    }
    
    struct node* current = head;
    while (current->next != NULL) {
        current = current->next;    
    }
    current->next = new_node;
    new_node->prev = current;
}

void insert_middle(int data, int position) {
    if (position < 1) {
        printf("kya bhaii??\n");
        return;
    }
    if (position == 1) {
        insert_begining(data);
        return;
    }
    
    struct node* current = head;
    for (int i = 1; i < position - 1 && current!=NULL ; i++) {
        if (current == NULL) {
            printf("invalid position!\n");
            return;
        }
        current = current->next;
    }
    
    if (current == NULL) {
        printf("invalid position!\n");
        return;
    }
    
    struct node* new_node = (struct node*) malloc(sizeof(struct node)); 
    if (new_node == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }
    new_node->data = data;
    
    new_node->next = current->next;
    new_node->prev = current;
    
    if (current->next != NULL) {
        current->next->prev = new_node;
    }
    current->next = new_node;
}

void deletion_beginning() {
    if (head == NULL) {
        printf("The linklist is empty.\n");
        return; 
    }
    
    struct node* temp = head;
    
    if (head->next == NULL) { 
        free(head);
        head = NULL;
        return;
    }
    
    head = head->next;
    head->prev = NULL;
    free(temp);
}
 
void delete_end() {
    if (head == NULL) {
        printf("The linklist is empty.\n");
        return;
    }
    if (head->next == NULL) { 
        free(head);
        head = NULL;
        return;
    }
    
    struct node* current = head;
    while (current->next != NULL) {
        current = current->next;
    }
    
    struct node* temp = current;
    current->prev->next = NULL;
    free(temp);
}

void delete_middle(int position) {
    if (position < 1 || head == NULL) {
        printf("not possible bro!!\n");
        return;
    }
    if (position == 1) {
        deletion_beginning(); 
        return;
    }
    
    struct node* current = head;
    for (int i = 1; i < position; i++) {
        if (current == NULL) {
            printf("try another position cutiee.\n");   
            return; 
        }
        current = current->next;
    }
    
    if (current == NULL) {
        printf("try another position cutiee.\n");   
        return;
    }
    
    current->prev->next = current->next;
    if (current->next != NULL) {
        current->next->prev = current->prev;
    }
    free(current);
}

void search(int key) {
    if (head == NULL) {
        printf("Not found !!\n");
        return;
    }
    
    struct node* current = head;
    int position = 1;
    while (current != NULL) {
        if (current->data == key) {
            printf("found at %d\n", position);
            return;
        }
        current = current->next;
        position++;
    }
    
    printf("Not found !!\n");
}

void display() {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }
    
    struct node* current = head;
    printf("List (Forward): NULL <- ");
    while (current != NULL) {
        printf("%d", current->data);
        if (current->next != NULL) {
            printf(" <=> ");
        }
        current = current->next;
    }
    printf(" -> NULL\n");
}

int get_length() {
    int count = 0;
    struct node* current = head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

int main() {
    int choice, data, position, key, total_elements;

    while (1) {
        printf("\n--- DOUBLY LINKED LIST OPERATIONS ---\n");
        printf("1. Smart Insert (By Position)\n"); 
        printf("2. Smart Delete (By Position)\n");
        printf("3. Search for an Element\n");
        printf("4. Display List\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter data to insert: ");
                scanf("%d", &data);
                printf("Enter position: ");
                scanf("%d", &position);

                total_elements = get_length();

                if (position == 1) {
                    printf("[Routing to: insert_begining]\n");
                    insert_begining(data);
                } 
                else if (position == total_elements + 1) {
                    printf("[Routing to: insert_end]\n");
                    insert_end(data);
                } 
                else {
                    printf("[Routing to: insert_middle]\n");
                    insert_middle(data, position);
                }
                display();
                break;

            case 2:
                if (head == NULL) {
                    printf("The linklist is empty.\n");
                    break;
                }
                printf("Enter position to delete: ");
                scanf("%d", &position);

                total_elements = get_length();

                if (position == 1) {
                    printf("[Routing to: deletion_beginning]\n");
                    deletion_beginning();
                } 
                else if (position == total_elements) {
                    printf("[Routing to: delete_end]\n");
                    delete_end();
                } 
                else {
                    printf("[Routing to: delete_middle]\n");
                    delete_middle(position);
                }
                display();
                break;

            case 3:
                printf("Enter element to search: ");
                scanf("%d", &key);
                search(key);
                break;

            case 4:
                display();
                break;

            case 5:
                printf("Exiting program. Goodbye!\n");
                exit(0);

            default:
                printf("Invalid choice! Please choose between 1 and 5.\n");
        }
    }
    return 0;
}