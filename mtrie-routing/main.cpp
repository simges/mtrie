#include <cstdlib>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "mtrie_node.h"
#include <cstring>
#include <cstdio>
#include <iostream>

static void init_node(mtrie_node* node, char* route, char* next_hop) {
    //populate_route(node, route);
    node->data = next_hop;

    node->parent = NULL;
    node->children[0] = NULL;
    node->children[1] = NULL;
};

static void get_prefix(char* route, bitmap_t* prefix, bitmap_t* wildcard) {
    uint8_t octets[4] = {0};
    uint8_t prefix_len = 0;
    sscanf(route, "%hhu.%hhu.%hhu.%hhu/%hhu", &octets[0], &octets[1], &octets[2], &octets[3], &prefix_len);

    std::cout << "Route: " << route << std::endl;
    std::cout << "Octets: " << (int)octets[0] << "." << (int)octets[1] << "." << (int)octets[2] << "." << (int)octets[3] << std::endl;

    *prefix = (octets[0] << 24)
             | (octets[1] << 16)
             | (octets[2] << 8)
             | octets[3];
    *wildcard = 1 << 31;
    std::cout << "Wildcard: " << std::hex << *wildcard << " 0xFF " << std::endl;
}

int main(void) {
    char route[] = "192.168.2.10/32";
    bitmap_t prefix;
    bitmap_t wildcard;
    get_prefix(route, &prefix, &wildcard);

    mtrie_node* new_node = (mtrie_node*)malloc(sizeof(mtrie_node));
    init_node(new_node, route, "next_hop_placeholder");

    add_node(new_node);
    return 0;
}