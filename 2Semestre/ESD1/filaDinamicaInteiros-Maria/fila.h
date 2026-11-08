typedef struct _Noh {
    int dado;
    struct _Noh *proximo;
} No;

typedef struct _Fila {
    No *inicio, *final;
} Fila;

void inicializar();
int verificarVazia();
int verificarCheia();
void inserir(int numero);
void imprimir();
int remover();

//Funcoes para testes automatizados
void testar1_VaziaFila();
void testar3_RemoverFila();
void testar4_RemoverFila(int quant);

