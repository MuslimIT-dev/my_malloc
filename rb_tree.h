#ifndef RB_TREE_H
#define RB_TREE_H

#include "memory.h"

// rb functions
void rb_insert(t_rb_node** root, t_rb_node* z);
void rb_delete(t_rb_node** root, t_rb_node* z);
t_rb_node* rb_search(t_rb_node* root, size_t size);

#endif