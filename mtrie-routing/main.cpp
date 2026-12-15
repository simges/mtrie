#include <cstdlib>
#include <stdint.h>
#include <cinttypes>
#include <cstdio>
#include <iostream>
#include "mtrie_node.h"

static void get_node(char* route, mtrie_node* node) {
    uint8_t octets[4] = {0};
    uint16_t prefix_len = 0;
    sscanf(route, "%hhu.%hhu.%hhu.%hhu/%hu", &octets[0], &octets[1], &octets[2], &octets[3], &prefix_len);

    node->prefix = (octets[0] << 24)
                   | (octets[1] << 16)
                   | (octets[2] << 8)
                   | octets[3];
    node->prefix_len = prefix_len;
    if (prefix_len == 32)
        node->wildcard = 0;
    else
        node->wildcard = 0xFFFFFFFFu >> prefix_len;
}

int main(void) {
    char route[][32] = {"1.2.3.4/32", "128.2.3.4/32", "0.0.0.0/0", "128.2.0.0/16"};
    for (int i = 0; i < sizeof(route) / sizeof(route[0]); ++i) {
        mtrie_node* new_node = (mtrie_node*)malloc(sizeof(mtrie_node));
        get_node(route[i], new_node);
        printf("Prefix 0x:    0x%" PRIX32 "\n", new_node->prefix);
        printf("Wildcard 0x:  0x%08" PRIX32 "\n", new_node->wildcard);
        std::cout << "Prefix Len: " << std::dec << new_node->prefix_len << std::endl;

        add_node(new_node);
    }
    return 0;
}