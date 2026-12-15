
#include "mtrie_node.h"
#include <cstdint>

bool exact_match(mtrie_node* node) {
    mtrie_node* node_orig = NULL;
    while (node_orig) {
        if (node_orig == node) {
            return true;
        }
        node_orig = node_orig->children[0]; // or children[1], depending on traversal logic
    }
    return false;
}