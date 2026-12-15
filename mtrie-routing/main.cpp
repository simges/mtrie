#include <cstdlib>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "mtrie_node.h"
#include <cstring>
#include <cstdio>
#include <iostream>

static void get_node(char* route, mtrie_node* node) {
    uint8_t octets[4] = {0};
    uint8_t prefix_len = 0;
    sscanf(route, "%hhu.%hhu.%hhu.%hhu/%hhu", &octets[0], &octets[1], &octets[2], &octets[3], &prefix_len);

    node->prefix = (octets[0] << 24)
                   | (octets[1] << 16)
                   | (octets[2] << 8)
                   | octets[3];
    node->prefix_len = prefix_len;
    node->wildcard = 0xFFFFFFFF << (32-prefix_len);
}

int main(void) {
    char route[] = "192.168.2.10/32";
    mtrie_node* new_node = (mtrie_node*)malloc(sizeof(mtrie_node));
    get_node(route, new_node);
    std::cout << "Wildcard: " << std::hex << new_node->wildcard << std::endl;
    std::cout << "Prefix: " << std::hex << new_node->prefix << std::endl;
    std::cout << "Prefix Len: " << std::dec << new_node->prefix_len << std::endl;

    add_node(new_node);
    return 0;
}