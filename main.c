
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 50

// Book Structure
struct Book
{
    int id;
    char title[MAX];
    char author[MAX];
    float rating;
};

// Linked List Node
struct Node
{
    struct Book data;
    struct Node *next;
};

// Binary Search Tree Node
struct TreeNode
{
    struct Book data;
    struct TreeNode *left;
    struct TreeNode *right;
};

// Check Duplicate Book ID
int idExists(struct Node *head, int id)
{
    while (head != NULL)
    {
        if (head->data.id == id)
            return 1;

        head = head->next;
    }

    return 0;
}

// Add Book
struct Node* addBook(struct Node *head, struct Book book)
{
    if (idExists(head, book.id))
    {
        printf("\nERROR: Book ID already exists!\n");
        return head;
    }

    struct Node *newNode =
        (struct Node*)malloc(sizeof(struct Node));

    if (newNode == NULL)
    {
        printf("\nMemory allocation failed!\n");
        return head;
    }

    newNode->data = book;
    newNode->next = NULL;

    if (head == NULL)
    {
        head = newNode;
    }
    else
    {
        struct Node *temp = head;

        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
    }

    printf("\nBook added successfully!\n");

    return head;
}

// Display All Books
void displayBooks(struct Node *head)
{
    if (head == NULL)
    {
        printf("\nNo books available!\n");
        return;
    }

    printf("\n========== BOOK LIST ==========\n");

    while (head != NULL)
    {
        printf("\nBook ID: %d", head->data.id);
        printf("\nTitle: %s", head->data.title);
        printf("\nAuthor: %s", head->data.author);
        printf("\nRating: %.1f\n", head->data.rating);

        head = head->next;
    }
}

// Insert Book into BST
struct TreeNode* insertTree(
    struct TreeNode *root,
    struct Book book)
{
    if (root == NULL)
    {
        struct TreeNode *newNode =
            (struct TreeNode*)malloc(sizeof(struct TreeNode));

        if (newNode == NULL)
            return NULL;

        newNode->data = book;
        newNode->left = NULL;
        newNode->right = NULL;

        return newNode;
    }

    if (book.id < root->data.id)
        root->left = insertTree(root->left, book);

    else if (book.id > root->data.id)
        root->right = insertTree(root->right, book);

    return root;
}

// Search Book in BST
struct TreeNode* searchTree(
    struct TreeNode *root,
    int id)
{
    if (root == NULL || root->data.id == id)
        return root;

    if (id < root->data.id)
        return searchTree(root->left, id);

    return searchTree(root->right, id);
}

// Free BST Memory
void freeTree(struct TreeNode *root)
{
    if (root == NULL)
        return;

    freeTree(root->left);
    freeTree(root->right);

    free(root);
}

// Search Book by ID
void searchByID(struct Node *head, int id)
{
    struct TreeNode *root = NULL;

    while (head != NULL)
    {
        root = insertTree(root, head->data);
        head = head->next;
    }

    struct TreeNode *result = searchTree(root, id);

    if (result != NULL)
    {
        printf("\nBOOK FOUND!");
        printf("\nID: %d", result->data.id);
        printf("\nTitle: %s", result->data.title);
        printf("\nAuthor: %s", result->data.author);
        printf("\nRating: %.1f\n", result->data.rating);
    }
    else
    {
        printf("\nBook not found!\n");
    }

    freeTree(root);
}

// Search Book by Title
void searchByTitle(struct Node *head, char title[])
{
    int found = 0;

    while (head != NULL)
    {
        if (strcmp(head->data.title, title) == 0)
        {
            printf("\nBOOK FOUND!");
            printf("\nID: %d", head->data.id);
            printf("\nTitle: %s", head->data.title);
            printf("\nAuthor: %s", head->data.author);
            printf("\nRating: %.1f\n", head->data.rating);

            found = 1;
        }

        head = head->next;
    }

    if (!found)
        printf("\nBook not found!\n");
}

// Sort Books by Rating
void sortBooks(struct Node *head)
{
    if (head == NULL)
    {
        printf("\nNo books to sort!\n");
        return;
    }

    struct Node *i, *j;
    struct Book temp;

    for (i = head; i != NULL; i = i->next)
    {
        for (j = i->next; j != NULL; j = j->next)
        {
            if (i->data.rating < j->data.rating)
            {
                temp = i->data;
                i->data = j->data;
                j->data = temp;
            }
        }
    }

    printf("\nBooks sorted by rating!\n");

    displayBooks(head);
}

// Book Recommendations
void recommendations(struct Node *head)
{
    int found = 0;

    printf("\n===== RECOMMENDED BOOKS =====\n");

    while (head != NULL)
    {
        if (head->data.rating >= 4.5)
        {
            printf("\n%s | Rating: %.1f",
                   head->data.title,
                   head->data.rating);

            found = 1;
        }

        head = head->next;
    }

    if (!found)
        printf("\nNo recommended books available!\n");

    printf("\n");
}

// Delete Book by ID
struct Node* deleteBook(struct Node *head, int id)
{
    struct Node *temp = head;
    struct Node *prev = NULL;

    while (temp != NULL && temp->data.id != id)
    {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL)
    {
        printf("\nBook not found!\n");
        return head;
    }

    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;

    free(temp);

    printf("\nBook deleted successfully!\n");

    return head;
}

// Free Linked List Memory
void freeList(struct Node *head)
{
    struct Node *temp;

    while (head != NULL)
    {
        temp = head;
        head = head->next;

        free(temp);
    }
}

// Main Function
int main()
{
    struct Node *head = NULL;
    struct Book book;

    int choice, id;
    char title[MAX];

    do
    {
        printf("\n\n===== BOOK MANAGEMENT SYSTEM =====");
        printf("\n1. Add Book");
        printf("\n2. Display Books");
        printf("\n3. Search by Book ID");
        printf("\n4. Search by Title");
        printf("\n5. Sort Books by Rating");
        printf("\n6. Book Recommendations");
        printf("\n7. Delete Book");
        printf("\n8. Exit");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input!\n");
            freeList(head);
            return 1;
        }

        switch (choice)
        {
            case 1:

                printf("\nEnter Book ID: ");

                if (scanf("%d", &book.id) != 1)
                {
                    printf("\nInvalid ID!\n");
                    freeList(head);
                    return 1;
                }

                if (book.id <= 0)
                {
                    printf("\nBook ID must be positive!\n");
                    break;
                }

                printf("Enter Book Title: ");
                scanf(" %49[^\n]", book.title);

                printf("Enter Author Name: ");
                scanf(" %49[^\n]", book.author);

                printf("Enter Rating (0-5): ");

                if (scanf("%f", &book.rating) != 1)
                {
                    printf("\nInvalid rating!\n");
                    freeList(head);
                    return 1;
                }

                if (book.rating < 0 || book.rating > 5)
                {
                    printf("\nRating must be between 0 and 5!\n");
                    break;
                }

                head = addBook(head, book);

                break;

            case 2:

                displayBooks(head);

                break;

            case 3:

                printf("\nEnter Book ID: ");

                if (scanf("%d", &id) != 1)
                {
                    printf("\nInvalid ID!\n");
                    freeList(head);
                    return 1;
                }

                searchByID(head, id);

                break;

            case 4:

                printf("\nEnter Book Title: ");
                scanf(" %49[^\n]", title);

                searchByTitle(head, title);

                break;

            case 5:

                sortBooks(head);

                break;

            case 6:

                recommendations(head);

                break;

            case 7:

                printf("\nEnter Book ID to delete: ");

                if (scanf("%d", &id) != 1)
                {
                    printf("\nInvalid ID!\n");
                    freeList(head);
                    return 1;
                }

                head = deleteBook(head, id);

                break;

            case 8:

                freeList(head);
                head = NULL;

                printf("\nAll memory released successfully!");
                printf("\nThank you for using the system!\n");

                break;

            default:

                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 8);

    return 0;
}
