#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "error.h"
#include "list.h"

// Node

struct node {
    void *val;
    struct node *next;
};

cn_status node_new(void *val, struct node **ptr) {
    struct node *n = malloc(sizeof(*n));

    if (n == NULL) return CN_ERROR_ALLOC;

    n->val = val;
    n->next = NULL;

    *ptr = n;

    return CN_SUCCESS;
}

// List

/* The list keeps 'back' pointer to achieve O(1) push_back action. */
struct list {
    struct node *front;
    struct node *back;
    int len;
};

static inline cn_status _get_bound_element(
    struct list *ptr,
    struct node *bound,
    void **val_ptr
) {
    assert(ptr != NULL);
    
    if (list_empty(ptr)) {
        *val_ptr = NULL;
        return CN_ERR_EMPTY;
    }

    *val_ptr = bound->val;

    return CN_SUCCESS;
}

static inline void _push_back(struct list *l, struct node *n) {
    l->back->next = n;
    l->back = n;
}

static inline void _push_front(struct list *l, struct node *n) {
    n->next = l->front;
    l->front = n;
}

static inline cn_status _push(
    struct list *l,
    void *val,
    void (*list_insert)(struct list *l, struct node *n)
) {
    assert(l != NULL);

    struct node *n;
    if (node_new(val, &n) == CN_ERROR_ALLOC) return CN_ERROR_ALLOC;

    if (list_empty(l)) {
        l->front = l->back = n;
    } else {
        list_insert(l, n);
    }

    l->len++;

    return CN_SUCCESS;
}

struct list *list_new(void) {
    struct list *l = malloc(sizeof(*l));

    if (l == NULL) return NULL;

    l->front = NULL;
    l->back = NULL;
    l->len = 0;
    
    return l;
}

void list_destroy(struct list **l) {
    if (l == NULL) return;
    if (*l == NULL) return;

    struct node *cur = (*l)->front;
    struct node *tmp;
    while (cur) {
        tmp = cur->next;
        free(cur);
        cur = tmp;
    }

    free(*l);
    *l = NULL;
}

void list_pop_front(struct list *l) {
    if (l == NULL) return;
    if (list_empty(l)) return;

    if (list_len(l) == 1) {
        free(l->front);
        l->front = NULL;
        l->back = NULL;
        l->len = 0;
        return;
    }

    struct node *cur = l->front;
    l->front = l->front->next;
    free(cur);

    l->len--;
}

/* [A] -> [B] -> [C] -> Nil
 *  ^cur   ^nxt
 *         ^cur   ^nxt
 * */
void list_pop_back(struct list *l) {
    if (l == NULL) return;
    if (list_empty(l)) return;

    if (list_len(l) == 1) {
        free(l->front);
        l->front = NULL;
        l->back = NULL;
        l->len = 0;
        return;
    }

    struct node *cur = l->front;
    while (cur->next->next != NULL) {
        cur = cur->next;
    }

    free(cur->next);
    cur->next = NULL;

    l->back = cur;
    l->len--;
}

/*
 * insert at 1, len 3
 *
 * [A] -> [B] -> [C] -> Nil
 *  ^cur   
 * */
cn_status list_insert(struct list *l, void *val, int pos) {
    if (l == NULL) return CN_ERROR_INVALID_ARG;
    if (pos < 0) return CN_ERROR_INVALID_ARG;
    if (pos > l->len) return CN_ERROR_INVALID_ARG;

    if (pos == 0 || list_empty(l)) {
        list_push_front(l, val);
        return CN_SUCCESS;
    }

    if (pos == l->len) {
        list_push_back(l, val);
        return CN_SUCCESS;
    }

    struct node *n;
    if (node_new(val, &n) == CN_ERROR_ALLOC)
        return CN_ERROR_ALLOC;

    struct node *cur = l->front;
    for (int j = 0; j < pos - 1; j++) 
        cur = cur->next;

    n->next = cur->next;
    cur->next = n;

    l->len++;

    return CN_SUCCESS;
}

cn_status list_push_back(struct list *ptr, void *val) {
    return _push(ptr, val, _push_back);
}

cn_status list_push_front(struct list *ptr, void *val) {
    return _push(ptr, val, _push_front);
}

cn_status list_back(struct list *ptr, void **val_ptr) {
    return _get_bound_element(ptr, ptr->back, val_ptr);
}

cn_status list_front(struct list *ptr, void **val_ptr) {
    return _get_bound_element(ptr, ptr->front, val_ptr);
}


inline int list_empty(const struct list *ptr) {
    assert(ptr != NULL);
    return ptr->len == 0;
}

inline int list_len(const struct list *ptr) {
    assert(ptr != NULL);
    return ptr->len;
}


#ifdef CN_TESTS
#include "test.h"

static struct list *l;

/* NOTE setup() and teardown() are called by RUN_TEST(). */

static inline void setup() {
    l = list_new();
}

static inline void teardown() {
    if (l != NULL) {
        list_destroy(&l);
        l = NULL;
    }
}

int test_create_destroy(void) {
    ASSERT(l->front == NULL, "List ptr initialization (front)");
    ASSERT(l->back == NULL, "List ptr initialization (back)");
    ASSERT(l->len == 0, "List ptr initialization (len)");

    list_destroy(&l);
    ASSERT(l == NULL, "List ptr reset after destruction");

    return 0;
}

int test_push_front(void) {
    int val = 0xBEEF;

    list_push_front(l, &val);

    ASSERT(l->front == l->back, "front == back");
    ASSERT(l->len == 1, "List contains 1 element");

    ASSERT(l->front->val == &val, "List front contains pushed value");
    ASSERT(*(int *)l->front->val == val, "List front value is untouched");

    return 0;
}

int test_push_multi(void) {
    int j;
    int vals[3] = { 0xBEEF, 0xBAD, 0xF00 };

    for (j = 0; j < 2; j++)
        list_push_front(l, &vals[j]);

    list_push_back(l, &vals[j]);

    ASSERT(l->front != l->back, "front != back");
    ASSERT(l->len == 3, "List contains 3 elements");

    ASSERT(l->front->val == &vals[1], "front -> [0xBAD]");
    ASSERT(*(int *)l->front->val == vals[1], "*front == 0xBAD");

    struct node *mid = l->front->next;
    ASSERT(mid->val == &vals[0], "front->next -> [0xBEEF]");
    ASSERT(*(int *)mid->val == vals[0], "*front->next == 0xBEEF");

    ASSERT(l->back->val == &vals[2], "back -> [0xF00]");
    ASSERT(*(int *)l->back->val == vals[2], "*back == 0xF00");

    ASSERT(mid->next == l->back, "Mid element points to back");

    return 0;
}

int test_pop_front(void) {
    int val = 42;
    list_push_back(l, &val);
    list_pop_front(l);

    ASSERT(l->front == NULL, "");
    ASSERT(l->back == NULL, "");
    ASSERT(l->len == 0, "");

    return 0;
}

int test_pop_multi(void) {
    int vals[3] = { 0xBEEF, 0xBAD, 0xF00 };

    for (int j = 0; j < 3; j++)
        list_push_back(l, &vals[j]);

    list_pop_front(l);
    list_pop_back(l);

    ASSERT(l->front->val == &vals[1], "");
    ASSERT(l->front == l->back, "");
    ASSERT(l->len == 1, "");

    ASSERT(l->front->next == NULL, "");

    return 0;
}

int test_capacity(void) {
    ASSERT(list_empty(l), "List is empty");
    ASSERT(list_len(l) == 0, "List has length 0");

    int val = 42;
    list_push_front(l, &val);
    
    ASSERT(!list_empty(l), "List is not empty");
    ASSERT(list_len(l) == 1, "List has length 1");

    return 0;
}

int test_depletion(void) {
    int val = 42;

    for (int i = 0; i < 5; i++)
        list_push_front(l, &val);

    for (int i = 5; i > 0; i--) {
        list_pop_front(l);
        ASSERT(l->len == i-1, "%");
    }

    ASSERT(l->front == NULL, "");
    ASSERT(l->back == NULL, "");
    ASSERT(l->len == 0, "");

    for (int i = 0; i < 5; i++)
        list_push_back(l, &val);

    for (int i = 5; i > 0; i--) {
        list_pop_back(l);
        ASSERT(l->len == i-1, "%");
    }

    ASSERT(l->front == NULL, "");
    ASSERT(l->back == NULL, "");
    ASSERT(l->len == 0, "");
    
    return 0;
}

int test_action_on_empty(void) {
    list_pop_back(l);
    list_pop_front(l);
    return 0;
}

int test_bounds_access(void) {
    int a = 0xBEEF;
    int b = 0xDEAD;
    void *val_ptr;

    ASSERT(list_front(l, &val_ptr) == CN_ERR_EMPTY, "Returns error status when called on empty list.");
    ASSERT(val_ptr == NULL, "Out param is set to NULL.");

    ASSERT(list_back(l, &val_ptr) == CN_ERR_EMPTY, "Returns error status when called on empty list.");
    ASSERT(val_ptr == NULL, "Out param is set to NULL.");

    list_push_back(l, &a); /* List => [0xBEEF]->Nil */

    ASSERT(list_front(l, &val_ptr) == CN_SUCCESS, "Returns success status when called on non-empty list.");
    ASSERT(*(int *)val_ptr == 0xBEEF, "Out param points to value.");

    ASSERT(list_back(l, &val_ptr) == CN_SUCCESS, "Returns success status when called on non-empty list.");
    ASSERT(*(int *)val_ptr == 0xBEEF, "Out param points to value.");

    list_push_front(l, &b); /* List => [0xDEAD]->[0xBEEF]->Nil */

    list_front(l, &val_ptr);
    ASSERT(*(int *)val_ptr == 0xDEAD, "Out param points to new value.");

    list_back(l, &val_ptr);
    ASSERT(*(int *)val_ptr == 0xBEEF, "Out param points to old value.");

    return 0;
}

int test_insert_at(void) {
    int vals[3] = { 0xBEEF, 0xBAD, 0xF00 };
    list_insert(l, &vals[0], 0);
    list_insert(l, &vals[2], list_len(l));
    list_insert(l, &vals[1], 1);

    ASSERT(l->len == 3, "");

    ASSERT(l->back->next == NULL, "back is last element");
    ASSERT(l->front->val == &vals[0], "");
    ASSERT(l->front->next->val == &vals[1], "");
    ASSERT(l->back->val == &vals[2], "");

    return 0;
}

int main(void) {
    int total = 0;
    int failed = 0;

    printf("[list_single]\n");

    RUN_TEST(test_create_destroy, total, failed);
    RUN_TEST(test_push_front, total, failed);
    RUN_TEST(test_push_multi, total, failed);
    RUN_TEST(test_pop_front, total, failed);
    RUN_TEST(test_pop_multi, total, failed);
    RUN_TEST(test_capacity, total, failed);
    RUN_TEST(test_depletion, total, failed);
    RUN_TEST(test_action_on_empty, total, failed);
    RUN_TEST(test_bounds_access, total, failed);
    RUN_TEST(test_insert_at, total, failed);

    printf("\n--- Test Summary ---\n");
    printf(" Total: %d\n", total);
    printf("Passed: %d\n", total - failed);
    printf("Failed: %d\n", failed);

    return 0;
}

#endif

