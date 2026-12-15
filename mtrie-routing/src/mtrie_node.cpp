#include "mtrie_node.h"

mtrie_node root = {
    .type = ROOT,
    .wildcard = 0,
    .prefix = 0,
    .prefix_len = 0,
    .children = {NULL, NULL},
    .parent = NULL
};
