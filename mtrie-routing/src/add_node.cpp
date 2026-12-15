
#include "mtrie_node.h"
#include <malloc.h>

static void split_node(mtrie_node* node, mtrie_node* daughter,
                       mtrie_node* niece __attribute__((unused))) {
    mtrie_node* node_orig = node;
    *daughter = (mtrie_node) {
        .wildcard = node_orig->wildcard,
        .prefix = node_orig->prefix,
        .prefix_len = node_orig->prefix_len,
       // .children[0] = node_orig->children[0],
       // .children[1] = node_orig->children[1],
        .parent = node_orig
    };

}

void add_node(mtrie_node* node) {
    mtrie_node* node_orig = &root;

    size_t len = 31 - node_orig->prefix_len;
    while (!(node_orig->wildcard & (1 << len))) {
        if ((node_orig->prefix & (1 << len)) != (node->prefix & (1 << len))) {
            break;
        }
        len--;
    }

    bool match_found = false;
    bitmap_t __attribute__((unused)) mask = 1 << node_orig->prefix_len;
    if (match_found) {
        mtrie_node* daughter = (mtrie_node*)malloc(sizeof(mtrie_node));
        mtrie_node* niece = (mtrie_node*)malloc(sizeof(mtrie_node));
        split_node(node, daughter, niece);
        return;
    }
};