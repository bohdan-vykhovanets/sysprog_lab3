#ifndef AST_H
#define AST_H

typedef struct Node {
    char node_type;
    
    struct Node *left;
    struct Node *right;
    
    int value;
    char *id;
} Node;

Node* create_op_node(char type, Node *left, Node *right);

Node* create_num_node(int value);

Node* create_id_node(char *id);

void generate_c_code(Node *node);

#endif // AST_H
