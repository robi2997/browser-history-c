#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tema1.h"

// Creeaza o pagina noua
Page *initPage(int id, char url[], char *description)
{
    Page *p = (Page *)malloc(sizeof(Page));
    p->id = id;
    strcpy(p->url, url);
    p->description = (char *)malloc(strlen(description) + 1);
    strcpy(p->description, description);

    return p;
}

// Creeaza pagina implicita
Page *initDefaultP()
{
    return initPage(0, "https://acs.pub.ro/\n", "Computer Science\n");
}

stack *initStack()
{
    stack *s = (stack *)malloc(sizeof(stack));
    s->head = NULL;
    return s;
}

// Goleste complet stiva(folosita in deschiderea unei pagini noi)
void cleanForward(stack *s)
{
    PNode *aux = s->head;
    while (aux)
    {
        PNode *temp = aux;
        aux = aux->next;

        free(temp->page.description);
        free(temp);
    }
    s->head = NULL;
}

void push(stack *s, Page *p)
{
    PNode *newNode = (PNode *)malloc(sizeof(PNode));

    newNode->page = *initPage(p->id, p->url, p->description);
    newNode->next = s->head;
    s->head = newNode;
}

void pop(stack *s)
{
    PNode *head = s->head;
    s->head = head->next;
    free(head);
}

// Initializare tab nou cu pagina implicita
Tab *initTab(Page *defaultPage)
{
    Tab *t = (Tab *)malloc(sizeof(Tab));
    t->id = 0;
    t->currentPage = defaultPage;
    t->backwardStack = initStack();
    t->forwardStack = initStack();
    return t;
}

// Creeaza lista circulara cu santinela
TabsList initTabsList()
{
    TabsList list;
    list.sentinel = (TabsNode *)malloc(sizeof(TabsNode));
    list.sentinel->tab = NULL;
    list.sentinel->next = list.sentinel;
    list.sentinel->prev = list.sentinel;

    return list;
}

// functii pentru eliberarea memoriei
void freeStack(stack *s)
{
    PNode *aux = s->head;
    while (aux)
    {
        PNode *temp = aux;
        aux = aux->next;

        free(temp->page.description);
        free(temp);
    }
    free(s);
}

void freePage(Page *p)
{
    if (p)
    {
        free(p->description);
        free(p);
    }
}

void freeTab(Tab *t)
{
    if (t)
    {
        freePage(t->currentPage);
        freeStack(t->backwardStack);
        freeStack(t->forwardStack);
        free(t);
    }
}

void freeBrowser(Browser *b)
{
    TabsNode *temp = b->list.sentinel->next;
    while (temp->tab)
    {
        TabsNode *tmp = temp;
        temp = temp->next;
        freeTab(tmp->tab);
        free(tmp);
    }
    free(b->list.sentinel);
    free(b);
}

// Creeaza un browser nou cu un tab initializat deja
Browser *initBrowser(Page *defaultPage)
{
    Browser *b = (Browser *)malloc(sizeof(Browser));
    Tab *tab = initTab(defaultPage);
    b->list = initTabsList();

    TabsNode *node = (TabsNode *)malloc(sizeof(TabsNode));
    node->tab = tab;
    node->next = b->list.sentinel;
    node->prev = b->list.sentinel;

    b->list.sentinel->next = node;
    b->list.sentinel->prev = node;
    b->current = node->tab;

    return b;
}

// Functie pentru operatia "NEW_TAB"
void newTab(Browser *b, int id)
{
    // Initializez pagina implicita
    Page *p = initDefaultP();
    Tab *t = initTab(p);

    // Creez nodul care va contine tab-ul
    TabsNode *newNode = (TabsNode *)malloc(sizeof(TabsNode));
    TabsNode *lastNode = b->list.sentinel->prev;

    // Completez legaturile din lista
    newNode->tab = t;
    newNode->next = b->list.sentinel;
    newNode->prev = lastNode;
    lastNode->next = newNode;
    b->list.sentinel->prev = newNode;

    t->id = id;
    b->current = newNode->tab;
}

// Functie pentru operatia "CLOSE"
void closeTab(Browser *b, FILE *fout)
{
    if (b->current->id == 0)
    {
        fprintf(fout, "403 Forbidden\n");
        return;
    }

    // Gasesc nod-ul care are tab-ul curent
    TabsNode *temp = b->list.sentinel->next;

    while (temp != b->list.sentinel)
    {
        if (temp->tab == b->current)
            break;
        temp = temp->next;
    }

    b->current = temp->prev->tab;

    // Scot nodul din lista
    temp->prev->next = temp->next;
    temp->next->prev = temp->prev;

    freeTab(temp->tab);
    free(temp);
}

// Functie pentru operatia "PRINT"
void printTab(Browser *b, FILE *fout)
{
    TabsNode *temp = b->list.sentinel->next;

    // Gasesc codul cu tab-ul curent
    while (temp != b->list.sentinel)
    {
        if (temp->tab == b->current)
            break;
        temp = temp->next;
    }

    TabsNode *start = temp;
    // Parcurg de la tab-ul curent pana la santinela spre dreapta
    do
    {
        fprintf(fout, "%d ", temp->tab->id);
        temp = temp->next;
    } while (temp->tab);

    temp = b->list.sentinel->next;
    // Afisez de la inceputul listei pana la tab -ul curent
    while (temp != start)
    {
        fprintf(fout, "%d ", temp->tab->id);
        temp = temp->next;
    }

    fprintf(fout, "\n");
    fprintf(fout, "%s", b->current->currentPage->description);
}

// Functie pentru "OPEN <ID>"
void openTab(Browser *b, int id, FILE *fout)
{
    TabsNode *temp = b->list.sentinel->next;

    while (temp != b->list.sentinel)
    {
        if (temp->tab->id == id)
        {
            b->current = temp->tab;
            return;
        }
        temp = temp->next;
    }
    fprintf(fout, "403 Forbidden\n");
}

// Functii pentru "NEXT" si "PREV"
void nextTab(Browser *b)
{
    TabsNode *temp = b->list.sentinel->next;

    while (temp != b->list.sentinel)
    {
        if (temp->tab == b->current)
            break;
        temp = temp->next;
    }

    temp = temp->next;

    if (!temp->tab)
        temp = temp->next;

    b->current = temp->tab;
}

void prevTab(Browser *b)
{
    TabsNode *temp = b->list.sentinel->next;

    while (temp != b->list.sentinel)
    {
        if (temp->tab == b->current)
            break;
        temp = temp->next;
    }

    temp = temp->prev;

    if (!temp->tab)
        temp = temp->prev;

    b->current = temp->tab;
}

// Functia pentru operatia "PAGE <ID>"
void pageOpen(Browser *b, FILE *fout, int id, Page **pages, int nrP)
{

    for (int i = 0; i < nrP; i++)
    {
        if (pages[i]->id == id)
        {
            // Salvez pagina curenta in stiva backward
            push(b->current->backwardStack, b->current->currentPage);

            // Sterg pagina curenta si o adaug pe cea noua
            freePage(b->current->currentPage);
            b->current->currentPage = initPage(id, pages[i]->url, pages[i]->description);

            // Golesc stiva forward
            cleanForward(b->current->forwardStack);
            return;
        }
    }
    fprintf(fout, "403 Forbidden\n");
}

// Functie pentru operatia de "PRINT_HISTORY <ID>"
void pagePrint(Browser *b, FILE *fout, int id)
{

    TabsNode *temp = b->list.sentinel->next;

    // Cauta tab-ul cu id-ul cerut
    while (temp->tab)
    {
        if (temp->tab->id == id)
            break;
        temp = temp->next;
    }
    if (!temp->tab)
    {
        fprintf(fout, "403 Forbidden\n");
        return;
    }

    // Afisez stiva forward in ordine inversa
    PNode *forwardHead = temp->tab->forwardStack->head;
    int len = 0;
    char *forwardUrl[55];

    while (forwardHead)
    {
        forwardUrl[len] = forwardHead->page.url;
        forwardHead = forwardHead->next;
        len++;
    }

    for (int i = len - 1; i >= 0; i--)
        fprintf(fout, "%s", forwardUrl[i]);

    fprintf(fout, "%s", temp->tab->currentPage->url);

    // Afisez stiva backward
    PNode *backHead = temp->tab->backwardStack->head;
    while (backHead)
    {
        fprintf(fout, "%s", backHead->page.url);
        backHead = backHead->next;
    }
}

// Functiile pentru operatiile "BACKWARD" si "FORWARD"
void backward(Browser *b, FILE *fout)
{
    PNode *back = b->current->backwardStack->head;

    if (!back)
    {
        fprintf(fout, "403 Forbidden\n");
        return;
    }

    push(b->current->forwardStack, b->current->currentPage);

    PNode *head = b->current->backwardStack->head;
    Page *newPage = initPage(head->page.id, head->page.url, head->page.description);
    b->current->currentPage = newPage;
    pop(b->current->backwardStack);
}

void forward(Browser *b, FILE *fout)
{
    PNode *forward = b->current->forwardStack->head;
    if (!forward)
    {
        fprintf(fout, "403 Forbidden\n");
        return;
    }

    push(b->current->backwardStack, b->current->currentPage);

    PNode *head = b->current->forwardStack->head;
    Page *newPage = initPage(head->page.id, head->page.url, head->page.description);
    b->current->currentPage = newPage;
    pop(b->current->forwardStack);
}

int main()
{
    FILE *fin = fopen("tema1.in", "r");
    FILE *fout = fopen("tema1.out", "w");

    int nrP, nrOp;
    fscanf(fin, "%d", &nrP);

    Page **pages = (Page **)malloc((nrP * sizeof(Page *)));

    for (int i = 0; i < nrP; i++)
    {
        int idPage;
        char url[50], descr[110];
        char buff[100];

        fscanf(fin, "%d", &idPage);

        fgets(buff, 50, fin);
        fgets(url, 50, fin);
        fgets(descr, 110, fin);
        pages[i] = initPage(idPage, url, descr);
    }

    Page *defaultP = initDefaultP();
    Browser *b = initBrowser(defaultP);

    fscanf(fin, "%d", &nrOp);

    int idTab = 0;
    char ops[50];

    for (int i = 0; i < nrOp; i++)
    {
        fscanf(fin, "%s", ops);

        if (strcmp(ops, "NEW_TAB") == 0)
        {
            idTab++;
            newTab(b, idTab);
        }
        else if (strcmp(ops, "PRINT") == 0)
        {

            printTab(b, fout);
        }
        else if (strcmp(ops, "CLOSE") == 0)
        {

            closeTab(b, fout);
        }
        else if (strcmp(ops, "OPEN") == 0)
        {
            int openId;
            fscanf(fin, "%d", &openId);
            openTab(b, openId, fout);
        }
        else if (strcmp(ops, "NEXT") == 0)
        {

            nextTab(b);
        }
        else if (strcmp(ops, "PREV") == 0)
        {

            prevTab(b);
        }
        else if (strcmp(ops, "PAGE") == 0)
        {
            int id;
            fscanf(fin, "%d", &id);
            pageOpen(b, fout, id, pages, nrP);
        }
        else if (strcmp(ops, "PRINT_HISTORY") == 0)
        {
            int id;
            fscanf(fin, "%d", &id);
            pagePrint(b, fout, id);
        }
        else if (strcmp(ops, "BACKWARD") == 0)
        {
            backward(b, fout);
        }
        else if (strcmp(ops, "FORWARD") == 0)
        {
            forward(b, fout);
        }
    }

    fclose(fin);
    fclose(fout);

    for (int i = 0; i < nrP; i++)
    {
        freePage(pages[i]);
    }
    free(pages);
    freeBrowser(b);

    return 0;
}