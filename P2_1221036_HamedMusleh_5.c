// NAME : HAMED MUSLEH , ID : 1221036 , Section : 5
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct node *stack;
typedef struct node1 *Queue;

struct node
{
    stack next_Stack;
    char newStr[20];
    char status[10];
    int index;
};

struct node1
{
    Queue next_Queue;
    Queue rear;
    char str[20];
};

int check = 0;
#define SIZE 1000

void display();
void printUndoStack(stack, stack);
void EnQueue(Queue, char *, stack, int);
void DeQueue(Queue);
void pushUndoStack(stack, stack);
void addBeforText(char *, char *, int);
void RemoveText(char *, char *delete, int);
void PerformUndo(stack, stack, char *);
void PerformRedo(stack, stack, char *);
void printRedoStack(stack, stack);
void pushUndoToSaveStack(stack, stack);
void pushSaveToUndo(stack, stack);
void pushRedoToSaveStack(stack, stack);
void pushSaveToRedo(stack, stack);
void DisposeStack(stack);

Queue makeEmptyQueue(Queue Q)
{
    Q = (Queue)malloc(sizeof(struct node1));
    if (Q == NULL)
        printf("out of the memory");
    Q->next_Queue = NULL;
    return Q;
}

stack makeEmpty_Stack(stack s)
{
    s = (stack)malloc(sizeof(struct node));
    if (s == NULL)
    {
        printf("out of the memory\n");
    }
    s->next_Stack = NULL;
    return s;
}

int main()
{
    char initialText[SIZE];
    char get;
    FILE *in;
    FILE *out;
    char newText[SIZE];
    int op;
    Queue Q = makeEmptyQueue(NULL);
    stack Undo = makeEmpty_Stack(NULL);
    stack Redo = makeEmpty_Stack(NULL);
    display();
    scanf("%d", &op);
    while (op != 9)
    {
        stack save = makeEmpty_Stack(NULL);
        char Befor[SIZE];
        char text[SIZE];
        char *c;
        int index;
        char *token;
        switch (op)
        {
        case 1:
            in = fopen("input.txt", "r");
            if(in == NULL)
            {
                printf("the file dose not exist\n");
                break;
            }
            fgets(initialText, sizeof(initialText), in);
            strncpy(newText, initialText, sizeof(newText));
            check++;
            printf("\nloaded done \n\n");
            fclose(in);
            break;
        case 2:
            if (check > 0)
            {
                printf("%s", initialText);
                break;
            }
            else
                printf("you must loaded the file\n");
            break;
        case 3:
            if (check > 0)
            {
                if (Redo->next_Stack != NULL)
                    DisposeStack(Redo);
                printf("Enter the new text\n");
                scanf("%c", &get);
                fgets(text, sizeof(text), stdin);
                text[strlen(text) - 1] = '\0';
                printf("Before What ?  press enter to insert last\n");
                fgets(Befor, sizeof(Befor), stdin);
                Befor[strlen(Befor) - 1] = '\0';
                c = strstr(newText, Befor);
                if (c == '\0' || Befor[0] == '\0')
                {
                    strcat(newText, text);
                    printf("%s\n", newText);
                    EnQueue(Q, text, Undo, -1); // index -1 for insert last
                    break;
                }
                index = strlen(newText) - strlen(c);
                addBeforText(newText, text, index);
                EnQueue(Q, text, Undo, index);
                printf("%s\n", newText);
                break;
            }
            else
                printf("you must loaded the file\n");
            break;
        case 4:
            if (check > 0)
            {
                if (Redo->next_Stack != NULL)
                    DisposeStack(Redo);
                printf("Enter the sentence you want to delete\n");
                scanf("%c", &get);
                fgets(text, sizeof(text), stdin);
                text[strlen(text) - 1] = '\0';
                c = strstr(newText, text);
                if (c == '\0')
                {
                    printf("%s This word does not exist\n", text);
                    break;
                }
                index = strlen(newText) - strlen(c);
                if ((size_t)index > strlen(newText))
                {
                    index = -1;
                    RemoveText(newText, text, index);
                    token = strtok(text, " ");
                    while (token != NULL)
                    {
                        stack s = (stack)malloc(sizeof(struct node));
                        strncpy(s->newStr, token, sizeof(s->newStr));
                        s->index = index;
                        index += strlen(token) + 1; // for space
                        strncpy(s->status, "remove", sizeof(s->status));
                        pushUndoStack(Undo, s);
                        token = strtok(NULL, " ");
                    }
                    printf("\n%s\n", newText);
                    break;
                }
                RemoveText(newText, text, index);
                token = strtok(text, " ");
                while (token != NULL)
                {
                    stack s = (stack)malloc(sizeof(struct node));
                    strncpy(s->newStr, token, sizeof(s->newStr));
                    s->index = index;
                    index += strlen(token) + 1; // for space +1;
                    strncpy(s->status, "remove", sizeof(s->status));
                    pushUndoStack(Undo, s);
                    token = strtok(NULL, " ");
                }
                printf("%s\n", newText);
                break;
            }
            else
                printf("you must loaded the file\n");
            break;
        case 5:
            if (check > 0)
            {
                if (Undo->next_Stack != NULL)
                    PerformUndo(Undo, Redo, newText);
                printf("%s\n", newText);
                break;
            }
            else
                printf("you must loaded file\n");
            break;
        case 6:
            if (check > 0)
            {
                if (Redo->next_Stack != NULL)
                    PerformRedo(Undo, Redo, newText);
                printf("%s\n", newText);
                break;
            }
            else
                printf("you must loaded file\n");
            break;
        case 7:
            if (check > 0)
            {
                printf("Undo stack :- \n");
                printUndoStack(Undo, save);
                printf("\nredo stack :-\n");
                printRedoStack(Redo, save);
                break;
            }
            else
                printf("you must loaded the file\n");
            break;
        case 8:
            if (check > 0)
            {
                out = fopen("output.txt", "w");
                fprintf(out, "%s", newText);
                break;
            }
            else
                printf("you must loaded file\n");

            break;
        default:
            printf("Error operation , try agin\n");
            break;
        }
        printf("\n");
        display();
        scanf("%d", &op);
        printf("\n");
    }
    fclose(out);
    DisposeStack(Redo);
    DisposeStack(Undo);
    printf("Good by\n");
    return 0;
}

void display()
{
    printf("enter the operation\n");
    printf("\n1. Load the input file which contains the initial text.\n");
    printf("2. Print the loaded text.\n");
    printf("3. Insert strings to the text.\n");
    printf("4. Remove strings from the text.\n");
    printf("5. Perform Undo operation\n");
    printf("6. Perform Redo operation\n");
    printf("7. Print the Undo Stack and the Redo stack\n");
    printf("8. Save the updated text to the output file.\n");
    printf("9. Exit\n\n");
}

void EnQueue(Queue Q, char *string, stack Undo, int index)
{
    Q->rear = Q;
    char *token = strtok(string, " ");
    // insert string to Queue
    while (token != NULL)
    {
        Queue newQ = (Queue)malloc(sizeof(struct node1));
        strncpy(newQ->str, token, sizeof(newQ->str));
        newQ->next_Queue = Q->rear->next_Queue;
        Q->rear->next_Queue = newQ;
        Q->rear = newQ;
        token = strtok(NULL, " ");
    }
    //  send Q to undo stack
    while (Q->next_Queue != Q->rear)
    {
        stack s = (stack)malloc(sizeof(struct node));
        strncpy(s->newStr, Q->next_Queue->str, sizeof(s->newStr));
        strcat(s->newStr, " ");
        s->index = index;
        if (index != -1)
            index += strlen(Q->next_Queue->str) + 1; // for space 
        strncpy(s->status, "insert", sizeof(s->status));
        pushUndoStack(Undo, s);
        DeQueue(Q);
    }
    //send the last node to stack
    if (Q->next_Queue == Q->rear)
    {
        stack s = (stack)malloc(sizeof(struct node));
        strncpy(s->newStr, Q->next_Queue->str, sizeof(s->newStr));
        s->newStr[strlen(s->newStr)] = '\0';
        s->index = index;
        strncpy(s->status, "insert", sizeof(s->status));
        pushUndoStack(Undo, s);
        DeQueue(Q);
    }
}

void DeQueue(Queue Q)
{
    //remove from Queue
    Queue front;
    front = Q->next_Queue;
    if (Q == NULL)
        printf("Queue dose not exist\n");
    Q->next_Queue = front->next_Queue;
    free(front);
}

void addBeforText(char *text, char *newText, int index)
{
    int size = strlen(text);
    int size1 = strlen(newText);
    // insert last
    if (index == -1)
    {
        strcat(text, newText);
        return;
    }
    // for shift array to the right
    for (int i = size - 1; i >= index; i--)
    {
        text[i + size1] = text[i];
    }
    // for insert text
    for (int i = 0; i < size1; i++, index++)
    {
        text[index] = newText[i];
    }
}

void RemoveText(char *text, char *delete, int index)
{
    int size = strlen(text);
    int size1 = strlen(delete);
    char *c = strstr(text, delete);
    //remove from last
    if (index == -1)
    {
        index = strlen(text) - strlen(c);
        for (int i = index; i < size; i++)
        {
            text[i] = text[i + size1];
        }
        return;
    }
    //remove before text
    for (int i = index; i < size; i++)
    {
        text[i] = text[i + size1];
    }
}

void Pop(stack s)
{
    //remove from the top of the stack
    stack ptr;
    if (s->next_Stack == NULL)
    {
        printf("Empty stack\n");
        return;
    }
    else
    {
        ptr = s->next_Stack;
        s->next_Stack = s->next_Stack->next_Stack;
        free(ptr);
    }
}

void pushUndoStack(stack Undo, stack s)
{
    // add node on the top of stack Undo
    s->next_Stack = Undo->next_Stack;
    Undo->next_Stack = s;
}

void pushUndoToSaveStack(stack Undo, stack save)
{
    //add the top of Undo to Save Stack
    stack s = (stack)malloc(sizeof(struct node));
    strncpy(s->newStr, Undo->newStr, sizeof(s->newStr));
    s->index = Undo->index;
    strncpy(s->status, Undo->status, sizeof(s->status));
    s->next_Stack = save->next_Stack;
    save->next_Stack = s;
}

void pushSaveToUndo(stack Undo, stack save)
{
    //add the top of the save to Undo stack
    stack s = (stack)malloc(sizeof(struct node));
    strncpy(s->newStr, save->newStr, sizeof(s->newStr));
    s->index = save->index;
    strncpy(s->status, save->status, sizeof(s->status));
    s->next_Stack = Undo->next_Stack;
    Undo->next_Stack = s;
}

void printUndoStack(stack Undo, stack save)
{
    if (Undo->next_Stack == NULL)
    {
        printf("Empty stack\n");
        return;
    }
    printf("Token  Operation  index\n\n");
    while (Undo->next_Stack != NULL)
    {
        printf("%s\t%s\t   %d\n", Undo->next_Stack->newStr, Undo->next_Stack->status, Undo->next_Stack->index);
        pushUndoToSaveStack(Undo->next_Stack, save);
        Pop(Undo);
    }
    // to save  Undo stack in save stack
    while (save->next_Stack != NULL)
    {
        pushSaveToUndo(Undo, save->next_Stack);
        Pop(save);
    }
}

void pushToRedoStack(stack Redo, stack s)
{
    if (Redo == NULL)
    {
        printf("Empty stack\n");
        return;
    }
    s->next_Stack = Redo->next_Stack;
    Redo->next_Stack = s;
}

void PerformUndo(stack Undo, stack Redo, char *text)
{
    stack ptr;
    ptr = Undo->next_Stack;
    if (ptr != NULL)
    {
        if (strcmp(ptr->status, "remove") == 0)
        {
            stack s = (stack)malloc(sizeof(struct node));
            strncpy(s->newStr, ptr->newStr, sizeof(s->newStr));
            strncpy(s->status, ptr->status, sizeof(s->status));
            s->index = ptr->index;
            Pop(Undo);
            pushToRedoStack(Redo, s);
            addBeforText(text, Redo->next_Stack->newStr, Redo->next_Stack->index);
            return;
        }
        stack s = (stack)malloc(sizeof(struct node));
        strncpy(s->newStr, ptr->newStr, sizeof(s->newStr));
        strncpy(s->status, ptr->status, sizeof(s->status));
        s->index = ptr->index;
        Pop(Undo);
        pushToRedoStack(Redo, s);
        RemoveText(text, s->newStr, s->index);
    }
}

void PerformRedo(stack Undo, stack Redo, char *text)
{
    stack ptr;
    ptr = Redo->next_Stack;
    if (ptr != NULL)
    {
        if (strcmp(ptr->status, "remove") == 0)
        {
            stack s = (stack)malloc(sizeof(struct node));
            strncpy(s->newStr, ptr->newStr, sizeof(s->newStr));
            strncpy(s->status, ptr->status, sizeof(s->status));
            s->index = ptr->index;
            Pop(Redo);
            pushUndoStack(Undo, s);
            RemoveText(text, s->newStr, s->index);
            return;
        }
        stack s = (stack)malloc(sizeof(struct node));
        strncpy(s->newStr, ptr->newStr, sizeof(s->newStr));
        strncpy(s->status, ptr->status, sizeof(s->status));
        s->index = ptr->index;
        Pop(Redo);
        pushUndoStack(Undo, s);
        addBeforText(text, s->newStr, s->index);
        text[strlen(text)] = '\0';
    }
}

void printRedoStack(stack Redo, stack save)
{
    if (Redo->next_Stack == NULL)
    {
        printf("Empty stack\n");
        return;
    }
    printf("Token  Operation  index\n\n");
    while (Redo->next_Stack != NULL)
    {
        printf("%s\t%s\t   %d\n", Redo->next_Stack->newStr, Redo->next_Stack->status, Redo->next_Stack->index);
        pushRedoToSaveStack(Redo->next_Stack, save);
        Pop(Redo);
    }
    //save the redo in a stack
    while (save->next_Stack != NULL)
    {
        pushSaveToRedo(Redo, save->next_Stack);
        Pop(save);
    }
}

void pushRedoToSaveStack(stack Redo, stack save)
{
    //add the top of Redo to save stack
    stack s = (stack)malloc(sizeof(struct node));
    strncpy(s->newStr, Redo->newStr, sizeof(s->newStr));
    s->index = Redo->index;
    strncpy(s->status, Redo->status, sizeof(s->status));
    s->next_Stack = save->next_Stack;
    save->next_Stack = s;
}

void pushSaveToRedo(stack Redo, stack save)
{
    //add the top of save to Redo stack
    stack s = (stack)malloc(sizeof(struct node));
    strncpy(s->newStr, save->newStr, sizeof(s->newStr));
    s->index = save->index;
    strncpy(s->status, save->status, sizeof(s->status));
    s->next_Stack = Redo->next_Stack;
    Redo->next_Stack = s;
}

void DisposeStack(stack s)
{
    // clear the stack
    stack ptr;
    ptr = s;
    while (ptr->next_Stack != NULL)
    {
        Pop(ptr);
        ptr = s;
    }
}