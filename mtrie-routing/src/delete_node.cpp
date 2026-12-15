#include "mtrie_node.h"
#include <malloc.h>

static void merge_nodes(mtrie_node* child __attribute__((unused)),
                        mtrie_node* parent __attribute__((unused)),
                        mtrie_node* out __attribute__((unused))) {
    // Implement the logic to merge child and parent nodes into out node
};

void delete_node(mtrie_node* node) {
    mtrie_node* parent = node->parent;
    if (parent->type == ROOT) {
        free(node);
        return; // Node has no parent, cannot merge
    }
    merge_nodes(node, parent, parent);
    free(node);
};