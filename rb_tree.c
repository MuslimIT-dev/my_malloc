#include "rb_tree.h"

// Rotate tree functions
static void left_rotate(t_rb_node** root, t_rb_node* x) {
    t_rb_node* y = x->right;
    x->right = y->left;
    if (y->left != NULL) y->left->parent = x;
    y->parent = x->parent;
    if (x->parent == NULL) *root = y;
    else if (x == x->parent->left) x->parent->left = y;
    else x->parent->right = y;
    y->left = x;
    x->parent = y;
}

static void right_rotate(t_rb_node** root, t_rb_node* y) {
    t_rb_node* x = y->left;
    y->left = x->right;
    if (x->right != NULL) x->right->parent = y;
    x->parent = y->parent;
    if (y->parent == NULL) *root = x;
    else if (y == y->parent->left) y->parent->left = x;
    else y->parent->right = x;
    x->right = y;
    y->parent = x;
}

// Recovery after insert
static void rb_insert_fixup(t_rb_node** root, t_rb_node* z) {
    while (z->parent != NULL && z->parent->color == RED) {
        if (z->parent == z->parent->parent->left) {
            t_rb_node* y = z->parent->parent->right;
            if (y != NULL && y->color == RED) {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->right) {
                    z = z->parent;
                    left_rotate(root, z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                right_rotate(root, z->parent->parent);
            }
        } else {
            t_rb_node* y = z->parent->parent->left;
            if (y != NULL && y->color == RED) {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            } else {
                if (z == z->parent->left) {
                    z = z->parent;
                    right_rotate(root, z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                left_rotate(root, z->parent->parent);
            }
        }
    }
    (*root)->color = BLACK;
}

void rb_insert(t_rb_node** root, t_rb_node* z) {
    t_rb_node* y = NULL;
    t_rb_node* x = *root;
    while (x != NULL) {
        y = x;
        if (z->key_size < x->key_size) x = x->left;
        else x = x->right;
    }
    z->parent = y;
    if (y == NULL) *root = z;
    else if (z->key_size < y->key_size) y->left = z;
    else y->right = z;
    z->left = NULL;
    z->right = NULL;
    z->color = RED;
    rb_insert_fixup(root, z);
}


// Looking for block (first block, which size >= size)
t_rb_node* rb_search(t_rb_node* node, size_t size) {
    t_rb_node* best_fit = NULL;
    while (node != NULL) {
        if (node->key_size >= size) {
            best_fit = node;
            node = node->left;
        } else {
            node = node->right;
        }
    }
    return best_fit;
}

// Looking for node with minimum key
static t_rb_node* tree_minimum(t_rb_node* node) {
    while (node->left != NULL) {
        node = node->left;
    }
    return node;
}

// Transplatation one node with other node
static void rb_transplant(t_rb_node** root, t_rb_node* u, t_rb_node* v) {
    if (u->parent == NULL) {
        *root = v;
    } else if (u == u->parent->left) {
        u->parent->left = v;
    } else {
        u->parent->right = v;
    }
    if (v != NULL) {
        v->parent = u->parent;
    }
}

// Recovery after deleting
static void rb_delete_fixup(t_rb_node** root, t_rb_node* x, t_rb_node* x_parent) {
    while (x != *root && (x == NULL || x->color == BLACK)) {
        if (x == x_parent->left) {
            t_rb_node* w = x_parent->right; // w - x brother
            // 1: w brother - red
            if (w->color == RED) {
                w->color = BLACK;
                x_parent->color = RED;
                left_rotate(root, x_parent);
                w = x_parent->right;
            }
            // 2: w brother - black and both children are black
            if ((w->left == NULL || w->left->color == BLACK) &&
                (w->right == NULL || w->right->color == BLACK)) {
                w->color = RED;
                x = x_parent;
                x_parent = x->parent;
            } else {
                // 3: w brother - black, left child is red, right - black
                if (w->right == NULL || w->right->color == BLACK) {
                    if (w->left != NULL) w->left->color = BLACK;
                    w->color = RED;
                    right_rotate(root, w);
                    w = x_parent->right;
                }
                // 4: w brother - black, right child is red
                w->color = x_parent->color;
                x_parent->color = BLACK;
                if (w->right != NULL) w->right->color = BLACK;
                left_rotate(root, x_parent);
                x = *root;
            }
        } else { // Symmetric, if x - right child
            t_rb_node* w = x_parent->left; // w - x brother
            // 1
            if (w->color == RED) {
                w->color = BLACK;
                x_parent->color = RED;
                right_rotate(root, x_parent);
                w = x_parent->left;
            }
            // 2
            if ((w->right == NULL || w->right->color == BLACK) &&
                (w->left == NULL || w->left->color == BLACK)) {
                w->color = RED;
                x = x_parent;
                x_parent = x->parent;
            } else {
                // 3
                if (w->left == NULL || w->left->color == BLACK) {
                    if (w->right != NULL) w->right->color = BLACK;
                    w->color = RED;
                    left_rotate(root, w);
                    w = x_parent->left;
                }
                // 4
                w->color = x_parent->color;
                x_parent->color = BLACK;
                if (w->left != NULL) w->left->color = BLACK;
                right_rotate(root, x_parent);
                x = *root;
            }
        }
    }
    if (x != NULL) {
        x->color = BLACK;
    }
}

// delete node z from tree with root = root
void rb_delete(t_rb_node** root, t_rb_node* z) {
    if (z == NULL) return;

    t_rb_node *y = z;
    t_rb_node *x = NULL;
    t_rb_node *x_parent = NULL;
    e_color y_original_color = y->color;

    if (z->left == NULL) {
        x = z->right;
        x_parent = z->parent;
        rb_transplant(root, z, z->right);
    } else if (z->right == NULL) {
        x = z->left;
        x_parent = z->parent;
        rb_transplant(root, z, z->left);
    } else {
        y = tree_minimum(z->right);
        y_original_color = y->color;
        x = y->right;
        
        if (y->parent == z) {
            x_parent = y;
        } else {
            x_parent = y->parent;
            rb_transplant(root, y, y->right);
            y->right = z->right;
            y->right->parent = y;
        }
        rb_transplant(root, z, y);
        y->left = z->left;
        y->left->parent = y;
        y->color = z->color;
    }

    if (y_original_color == BLACK) {
        rb_delete_fixup(root, x, x_parent);
    }
}