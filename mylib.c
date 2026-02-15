#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

struct list_node
{
    size_t size;
    int is_free;
    struct list_node *next;
};
struct list_node *header = NULL;
void *my_malloc(size_t size)
{
    struct list_node *p = header;
    struct list_node *last = header;
    while (p != NULL)
    {
        if (p->is_free && p->size >= size)
        {
            if (p->size == size)
            {
                p->is_free = 0;
                // p->size = size; // unnecessary
                return (void *)p + sizeof(struct list_node);
            }
            else
            { // Node splitting is reqd
                int leftover_size = p->size - size - sizeof(struct list_node);
                void *ret = (void *)p + sizeof(struct list_node);
                struct list_node *splitted_node = (struct list_node *)((char *)p + sizeof(struct list_node) + size);
                splitted_node->is_free = 1;
                splitted_node->next = p->next;
                splitted_node->size = leftover_size;
                p->next = splitted_node;
                p->size = size;
                p->is_free = 0;
                return ret;
            }
        }
        last = p;
        p = p->next;
    }
    if (p == NULL)
    {
        struct list_node *nextBlk = sbrk(sizeof(struct list_node) + size);
        nextBlk->is_free = 0;
        nextBlk->size = size;
        nextBlk->next = NULL;
        if (last == NULL)
        { // empty list
            header = nextBlk;
        }
        else
        { // list has some items
            last->next = nextBlk;
        }

        return (void *)(nextBlk + 1);
    }
}
void my_free(void *ptr)
{
    if (ptr == NULL)
        return;

    struct list_node *node_ptr = (struct list_node *)ptr - 1;

    if (node_ptr->next == NULL)
    {
        size_t size_to_free = node_ptr->size + sizeof(struct list_node);

        if (node_ptr == header)
        {
            header = NULL;
        }
        else
        {
            struct list_node *p = header;
            while (p != NULL && p->next != node_ptr)
            {
                p = p->next;
            }
            if (p != NULL)
            {
                p->next = NULL;
            }
        }
        sbrk(0 - size_to_free);
        return;
    }
    node_ptr->is_free = 1;
}