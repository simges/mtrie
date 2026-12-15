#ifndef MTRIE_NODE_H
#define MTRIE_NODE_H

#include <cstddef>
#include <cstdint>
#include <stdbool.h>

typedef uint32_t bitmap_t;
typedef enum {
    ROOT,
    INTERNAL,
    LEAF
} node_type;

/*
 * Example:
 *   ROOT
 *    |
 *    +-- INTERNAL
 *    |     |
 *    |     +-- LEAF
 *    |
 *    +-- dont_care
 * Route : 1.2.3.4/24
 * Prefix:           00000001 00000010 00000011 00000100
 * Wildcard:         00000000 00000000 00000000 11111111
 * Effective Prefix: 00000001 00000010 00000011 xxxxxxxx
 */
typedef struct mtrie_node {
    node_type type;    // LEAF
    bitmap_t wildcard; // 00000000 11111111 11111111 11111111
    bitmap_t prefix;
    uint16_t prefix_len;

    struct mtrie_node* children[2];
    struct mtrie_node* parent {nullptr};
    struct mtrie_node* dont_care {nullptr};
    const char* data {"1.2.3.4/32"};     // temp const next_hop for any route
} mtrie_node;

extern mtrie_node root;


void add_node(mtrie_node* node);
void delete_node(mtrie_node* node);

bool exact_match(mtrie_node* node); // used to check if a node exists
void longest_prefix_match(mtrie_node* node); // used in lookup operations

bitmap_t effective_prefix(mtrie_node* node);

#endif // MTRIE_NODE_H