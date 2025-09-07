#ifndef CN_LIST_H
#define CN_LIST_H

#include "error.h"

typedef struct list List;

/* Create a new, empty linked list. */
List *list_new(void);

/* Destroy the provided linked list.
 *
 * The destruction process drops all the related content.
 * The provided pointer is set to NULL. */
void list_destroy(List **l);

/* Insert provided value into list at specified position.
 *
 * This function behaves like push_front or push_back in case the provided
 * position is 0 or greater than or equal to the length of the list
 * respectively.
 *
 * If provided position il less than zero, an error is returned. (or wrap?) */
cn_status list_insert(List *l, void *val, int pos);

/* Removes the element at the back of the list.
 *
 * List size is reduced by one.
 *
 * Complexity: varies. Singly linked list O(n), Doubly linked list O(1) */
void list_pop_back(List *l);

/* Removes the element at the front of the list.
 *
 * List size is reduced by one.
 *
 * Complexity: O(1) */
void list_pop_front(List *l); // XXX

/* Insert provided value at the back of the list.
 *
 * This operation has time complexity O(1).
 *
 * Returns:
 *   - CN_SUCCESS on successful operation.
 *   - CN_ERR_ALLOC if the operation fails due to mem allocation problems. */
cn_status list_push_back(List *l, void *val);

/* Insert provided value at the front of the list.
 *
 * This operation has time complexity O(1).
 *
 * Returns:
 *   - CN_SUCCESS on successful operation.
 *   - CN_ERR_ALLOC if the operation fails due to mem allocation problems. */
cn_status list_push_front(List *ptr, void *val);

/* Access the element at the back of the list.
 *
 * This operation has time complexity O(1). The output param 'val_ptr' will
 * pont to the value on success.
 *
 * Returns:
 *   - CN_SUCCESS on successful operation.
 *   - CN_ERR_EMPTY if the operation is attempted on an empty list. */
cn_status list_back(List *ptr, void **val_ptr);

/* Access the element at the front of the list.
 *
 * This operation has time complexity O(1). The output param 'val_ptr' will
 * pont to the value on success.
 *
 * Returns:
 *   - CN_SUCCESS on successful operation.
 *   - CN_ERR_EMPTY if the operation is attempted on an empty list. */
cn_status list_front(List *ptr, void **val_ptr);

/* Test if the provided list is empty.
 *
 * Returns:
 *   - 1 if the provided list is empty. 
 *   - 0 otherwise. */
int list_empty(const List *ptr);

/* Get the number of elements contained in the provided list. */
int list_len(const List *ptr);

#endif /* CN_LIST_H */

