#include <stdio.h>
#include <stdlib.h>

struct Item
{
    int key, priority;
    long long price, sum;
    int count;
    struct Item *left, *right;
};

// Returns count if not null else 0
int safe_count(struct Item *t)
{
    return t ? t->count : 0;
}

// Returns sum if not null else 0
long long safe_sum(struct Item *t)
{
    return t ? t->sum : 0;
}

// Pull Cumulate sum and count
// its done after every split to be correct
void pull(struct Item *t)
{
    if (!t)
        return;
    t->sum = t->price + safe_sum(t->left) + safe_sum(t->right);
    t->count = 1 + safe_count(t->left) + safe_count(t->right);
}
// Splits tree based on key compared to Item key
// calls pull to calculate sum and count
// And it sets Items to correct side
void split(struct Item *t, int key, struct Item **l, struct Item **r)
{
    if (!t)
        *l = *r = NULL;
    else if (t->key <= key)
    {
        split(t->right, key, &t->right, r);
        pull(t);
        *l = t;
    }
    else
    {
        split(t->left, key, l, &t->left);
        pull(t);
        *r = t;
    }
}
// Merges two items L and R where all keys L < R in one.
// still containing Root Behavior (higher prio = higher)
void merge(struct Item **t, struct Item *l, struct Item *r)
{
    if (!l || !r)
        *t = l ? l : r;
    else if (l->priority > r->priority)
    {
        merge(&l->right, l->right, r);
        pull(l);
        *t = l;
    }
    else
    {
        merge(&r->left, l, r->left);
        pull(r);
        *t = r;
    }
}

// Initializes a new node with the given key and price.
void init_node(struct Item *w, int key, long long price)
{
    w->key = key;
    w->priority = rand();
    w->price = price;
    w->sum = price;
    w->count = 1;
    w->left = NULL;
    w->right = NULL;
}
// Initializes a new node with the given key and price.
void insert(struct Item **root, int key, long long price)
{
    struct Item *l, *m, *r;

    // Split the tree to isolate any existing node with the exact same key
    // The first split separates keys < key into 'l'
    split(*root, (int)((long long)key - 1), &l, &r);
    // The second split separates the exact key into m (if it exists) and keys > key into r.
    split(r, key, &m, &r);
    if (m) // delete old if existed
        free(m);

    struct Item *item = (struct Item *)malloc(sizeof(struct Item));
    init_node(item, key, price);
    // Merge everything back together: left subtree + new item, then + right subtree
    struct Item *tmp;
    merge(&tmp, l, item);
    merge(root, tmp, r);
}
// Deletes an item from the Treap based on its key
void remove_item(struct Item **root, int key)
{
    struct Item *l, *m, *r;
    // Isolate the node to be deleted into m using two splits
    split(*root, (int)((long long)key - 1), &l, &r);
    split(r, key, &m, &r);
    if (m) // free if existed
        free(m);
    // Merge l and r back
    merge(root, l, r);
}
// Calculates the sum of prices for all nodes within the key range [id_min, id_max]
long long range_sum(struct Item **root, int id_min, int id_max)
{
    if (id_min > id_max) // Return 0 if the range is invalid
        return 0;

    struct Item *l, *mid, *r;
    // Extract the exact range of keys into the mid
    // First split l contains keys < id_min
    split(*root, (int)((long long)id_min - 1), &l, &r);
    // Second split: 'mid' contains keys <= id_max (id_min <= key <= id_max)
    split(r, id_max, &mid, &r);
    // The result is pre-calculated in the sum property of the root of subtree.
    long long result = safe_sum(mid);
    // Reconstruct the original tree by merging everything back
    struct Item *tmp;
    merge(&tmp, l, mid);
    merge(root, tmp, r);

    return result;
}

void free_tree(struct Item *t)
{
    if (!t)
        return;
    free_tree(t->left);
    free_tree(t->right);
    free(t);
}

int main()
{
    struct Item *root = NULL;
    int n;
    // Read number of operations
    scanf("%d", &n);
    // Read the number of operations
    while (n--)
    {
        char op;
        scanf(" %c", &op);
        // Add/Update: Read key and price then insert into the treap
        if (op == 'A')
        {
            int key;
            long long price;
            scanf("%d %lld", &key, &price);
            insert(&root, key, price);
        }
        // Delete: Read key and remove it
        else if (op == 'D')
        {
            int key;
            scanf("%d", &key);
            remove_item(&root, key);
        }
        // Sum: Read the minimum and maximum ID range
        else if (op == 'S')
        {
            int id_min, id_max;
            scanf("%d %d", &id_min, &id_max);
            printf("%lld\n", range_sum(&root, id_min, id_max));
        }
        // Count: Print the total number of items
        else if (op == 'C')
        {
            printf("%d\n", safe_count(root));
        }
    }
    // Free the allocated memory for the treap
    free_tree(root);
    return 0;
}