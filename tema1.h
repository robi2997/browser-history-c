/* RADULESCU Robert - 315CC */
typedef struct page
{
    int id;
    char url[50];
    char *description;
} Page;

typedef struct pagenode
{
    Page page;
    struct pagenode *next;
} PNode;

typedef struct stack
{
    struct pagenode *head;
} stack;

typedef struct tab
{   int id;
    struct page *currentPage;
    struct stack *backwardStack;
    struct stack *forwardStack;

} Tab;

typedef struct tabsNode{
    struct tab *tab;
    struct tabsNode *prev;
    struct tabsNode *next;
 }TabsNode;
 
typedef struct tabsList{
    TabsNode *sentinel;
} TabsList;

typedef struct browser
{
    struct tab *current;
    TabsList list;
} Browser;



