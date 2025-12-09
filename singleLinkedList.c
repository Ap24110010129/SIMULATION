#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

struct node *head = NULL, *tail = NULL;

struct node* createNode(int data) {
    struct node *newnode = (struct node*)malloc(sizeof(struct node));
    newnode->data = data;
    newnode->next = NULL;
    return newnode;
}

void printList() {
    struct node *temp = head;

    if(temp == NULL) {
        printf("\nList is EMPTY\n");
        return;
    }

    printf("\nLinked List: ");
    while(temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

void insert_at_beg(int data) {
    struct node *newnode = createNode(data);

    if(head == NULL) {
        head = tail = newnode;
    } else {
        newnode->next = head;
        head = newnode;
    }
}

void insert_at_end(int data) {
    struct node *newnode = createNode(data);

    if(head == NULL) {
        head = tail = newnode;
    } else {
        tail->next = newnode;
        tail = newnode;
    }
}

void insert_at_pos(int data, int pos) {
    if(pos <= 0) {
        printf("Invalid position\n");
        return;
    }

    if(pos == 1) {
        insert_at_beg(data);
        return;
    }

    struct node *temp = head;
    int i = 1;

    while(i < pos - 1 && temp != NULL) {
        temp = temp->next;
        i++;
    }

    if(temp == NULL) {
        printf("Position out of range\n");
        return;
    }

    struct node *newnode = createNode(data);
    newnode->next = temp->next;
    temp->next = newnode;

    if(newnode->next == NULL)
        tail = newnode;
}

void delete_at_beg() {
    if(head == NULL) {
        printf("List is empty\n");
        return;
    }

    struct node *dnode = head;
    head = head->next;

    if(head == NULL)
        tail = NULL;

    free(dnode);
}

void delete_at_end() {
    if(head == NULL) {
        printf("List is empty\n");
        return;
    }

    if(head == tail) {
        free(head);
        head = tail = NULL;
        return;
    }

    struct node *temp = head;
    while(temp->next != tail) {
        temp = temp->next;
    }

    free(tail);
    tail = temp;
    tail->next = NULL;
}

void delete_at_pos(int pos) {
    if(head == NULL) {
        printf("List is empty\n");
        return;
    }

    if(pos == 1) {
        delete_at_beg();
        return;
    }

    struct node *temp = head;
    int i = 1;

    while(i < pos - 1 && temp->next != NULL) {
        temp = temp->next;
        i++;
    }

    if(temp->next == NULL) {
        printf("Position out of range\n");
        return;
    }

    struct node *dnode = temp->next;
    temp->next = dnode->next;

    if(dnode == tail)
        tail = temp;

    free(dnode);
}

void search(int key) {
    struct node *temp = head;
    int pos = 1;

    while(temp != NULL) {
        if(temp->data == key) {
            printf("Element %d found at position %d\n", key, pos);
            return;
        }
        temp = temp->next;
        pos++;
    }

    printf("Element not found\n");
}

int main() {
    int choice, data, pos;

    do {
        printf("\n---- MENU ----\n");
        printf("1. Insert at beginning\n");
        printf("2. Insert at end\n");
        printf("3. Insert at position\n");
        printf("4. Delete at beginning\n");
        printf("5. Delete at end\n");
        printf("6. Delete at position\n");
        printf("7. Search\n");
        printf("8. Display\n");
        printf("9. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter data: ");
                scanf("%d", &data);
                insert_at_beg(data);
                break;

            case 2:
                printf("Enter data: ");
                scanf("%d", &data);
                insert_at_end(data);
                break;

            case 3:
                printf("Enter data: ");
                scanf("%d", &data);
                printf("Enter position: ");
                scanf("%d", &pos);
                insert_at_pos(data, pos);
                break;

            case 4:
                delete_at_beg();
                break;

            case 5:
                delete_at_end();
                break;

            case 6:
                printf("Enter position: ");
                scanf("%d", &pos);
                delete_at_pos(pos);
                break;

            case 7:
                printf("Enter element to search: ");
                scanf("%d", &data);
                search(data);
                break;

            case 8:
                printList();
                break;

            case 9:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice\n");
        }

    } while(choice != 9);

    return 0;
}
