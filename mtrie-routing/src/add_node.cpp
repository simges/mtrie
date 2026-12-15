
#include "mtrie_node.h"
#include <cstdio>
#include <malloc.h>
#include <iostream>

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

static void print_traversal(const mtrie_node* node, unsigned depth = 0) {
    if (node == nullptr) {
        return;
    }

    char prefix[16];
    std::snprintf(prefix, sizeof(prefix), "%u.%u.%u.%u",
                  (node->prefix >> 24) & 0xff,
                  (node->prefix >> 16) & 0xff,
                  (node->prefix >> 8) & 0xff,
                  node->prefix & 0xff);

    std::cout << std::string(depth * 2, ' ')
              << "prefix=" << prefix
              << ", prefix_len=" << node->prefix_len << '\n';

    print_traversal(node->children[0], depth + 1);
    print_traversal(node->children[1], depth + 1);
}

void add_node(mtrie_node* node) {
    mtrie_node* parent = &root;
    // wildcard = 0x00000000
    // prefix_len = 0

    if ((node->prefix & 0x80000000u) == 0x80000000u) {
        if (parent->children[1] == nullptr) {
            node->parent = parent;
            parent->children[1] = node;
        }
    } else {
        if (parent->children[0] == nullptr) {
            node->parent = parent;
            parent->children[0] = node;
        }
    }

    print_traversal(&root);
};