#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

Node* create_op_node(char type, Node *left, Node *right) {
    Node *node = (Node*) malloc(sizeof(Node));
    if (node == NULL) {
        fprintf(stderr, "Memory allocation error\n");
        exit(1);
    }
    node->node_type = type;
    node->left = left;
    node->right = right;
    node->id = NULL;
    return node;
}

Node* create_num_node(int value) {
    Node *node = (Node*) malloc(sizeof(Node));
    if (node == NULL) {
        fprintf(stderr, "Memory allocation error\n");
        exit(1);
    }
    node->node_type = 'N';
    node->value = value;
    node->left = NULL;
    node->right = NULL;
    node->id = NULL;
    return node;
}

Node* create_id_node(char *id) {
    Node *node = (Node*) malloc(sizeof(Node));
    if (node == NULL) {
        fprintf(stderr, "Memory allocation error\n");
        exit(1);
    }
    node->node_type = 'I';
    node->id = id;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void generate_c_code(Node *node) {
    if (!node) return;

    switch(node->node_type) {
        case ';':
            generate_c_code(node->left);
            printf(";\n\t");
            generate_c_code(node->right);
            break;
        
        case '=':
            printf("int %s = ", node->left->id);
            generate_c_code(node->right);
            break;

        case 'P':
            printf("printf(\"%%d\\n\", ");
            generate_c_code(node->left);
            printf(")");
            break;

        case '+':
        case '-':
        case '*':
        case '/':
            printf("(");
            generate_c_code(node->left);
            printf(" %c ", node->node_type);
            generate_c_code(node->right);
            printf(")");
            break;
        
        case 'N':
            printf("%d", node->value);
            break;

        case 'I':
            printf("%s", node->id);
            break;
        
        default:
            fprintf(stderr, "Unknown node type: %c\n", node->node_type);
            break;
    }
}
