#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct _Aluno {
    char nome[50];
    char prontuario[10];
    float altura;
} Aluno;

typedef struct _Noh {
    Aluno dado;
    struct _Noh *proximo;
} No;

typedef struct _Fila {
    No *inicio, *final;
} Fila;

Fila f;

void imprimirAluno(Aluno aux);

void inicializar() {
	f.inicio = NULL;
	f.final = NULL;
}

int verificarVazia() {
	if (f.final == NULL)
		return 1;
	return 0;
}

void inserir(Aluno dado) {
    //aloca memoria para um novo noh da fila
	No *novoNoh = (No *) malloc(sizeof(No));
    //se foi alocado memoria, adiciona o novoNo no fim da fila
	if (novoNoh != NULL) {
        //guarda o numero a inserir na fila na variavel dado do novoNo
		novoNoh->dado = dado;
        //o novoNo sera o ultimo elemento da fila, logo nao tem próximo
		novoNoh->proximo = NULL;
        //se a fila estiver vazia, o novoNo sera tambem o inicio da fila
		if (verificarVazia()) {
			f.inicio = novoNoh;
		} else {
        	//se ja tiver elementos na fila, adiciona o novoNo apos o noh que estah no final da fila
			f.final->proximo = novoNoh;
		}
        //atualiza o final da fila para que seja o novoNo
		f.final = novoNoh;
	} else {
    	//senao informa o usuario que nao ha mais memoria
		printf("Nao ha memoria disponivel.");
	}
}

void imprimir() {
    //verificar se a fila nao estah vazia
	if (!verificarVazia()) {
	    //Declara uma variavel ponteiro auxiliar para percorrer os nohs da fila
		No *aux = f.inicio;
        //comeca a percorre a fila do inicio enquanto nao chegar no fim
		for (aux = f.inicio; aux != NULL; aux = aux->proximo) {
 	        //imprimir o dado do noh apontado por aux
			imprimirAluno(aux->dado);
		}
	} else {
		//se estiver vazia, informa o usuario
		printf("A fila estah vazia.");
	}
}

Aluno remover() {
    //verificar se a fila nao estah vazia
	if (!verificarVazia()) {
        //cria variavel que vai apontar para o noh a ser removido
		No *aux = NULL;
        //cria variavel para guardar o dado do noh a ser removido
		Aluno removido;
        //aux aponta para o noh do inicio da fila
		aux = f.inicio;
        //dado ira guardar o elemento do inicio da fila
		removido = f.inicio->dado;
        //atualizar o inicio da fila
		f.inicio = f.inicio->proximo;
        //se o noh removido for o no final da fila, atualiza o final da fila
		if (aux->proximo == NULL)
			f.final = NULL;
        //libera a memoria ocupada pelo noh removido
		free(aux);
        //retorna o valor do noh removido
		return removido;
	} else {
    	//se a fila estiver vazia, informa o usuario
		printf("A fila estah vazia.");
	}
}

int verificarOrdemAlfabetica() {
    //verificar se a fila nao estah vazia
	if (!verificarVazia()) {
	    //Declara uma variavel ponteiro auxiliar para percorrer os nohs da fila
		No *aux = f.inicio;
        //comeca a percorre a fila do inicio enquanto nao chegar no fim
		for (aux = f.inicio; aux != NULL; aux = aux->proximo) {
      No *proximoNoh = aux->proximo;
      if (proximoNoh != NULL && strcmp(aux->dado.nome, proximoNoh->dado.nome) > 0)
        return 0;
		}
	}
  return 1;
}

void totalFila() {
    int temp = 0;
    No *aux = f.inicio;
    
    for (aux = f.inicio; aux != NULL; aux = aux->proximo)
        temp++;
        
    printf("A quantidade de elementos na fila eh de: %d", temp);
}

Aluno receberAluno() {
    Aluno aux;
    
    printf("Digite o nome: ");
    scanf("%s", aux.nome);
    printf("Digite o prontuario: ");
    scanf("%s", aux.prontuario);
    printf("Digite a altura: ");
    scanf("%f", &aux.altura);
    
    return aux;
}

void imprimirAluno(Aluno aux) {
    printf("\nNome: %s", aux.nome);
    printf("\nProntuario: %s", aux.prontuario);
    printf("\nAltura: %.2f", aux.altura);
}

int main(int argc, char *argv[]) {
	Aluno temp;
	int opcao, teste;
	inicializar();

	do {
		//exibir o menu
		printf("\n    MENU");
		printf("\n1. Inicializar");
		printf("\n2. Inserir");
		printf("\n3. Remover");
		printf("\n4. Imprimir");
		printf("\n5. Total de itens na fila");
		printf("\n6. Ta em ordem alfabetica?");
		printf("\n7. Sair");
		printf("\nDigite a opcao desejada: ");
		
		//ler a opcao desejada pelo usuario
		scanf("%d", &opcao);
		
		//processar a funcionalidade
		switch(opcao) {
			case 1:
				inicializar();
				break;
			case 2:
				temp = receberAluno();
				inserir(temp);
				break;
			case 3:
				temp = remover();
				imprimirAluno(temp);
				break;
			case 4:
				imprimir();
				break;
			case 5:
			    totalFila();
			    break;
			case 6:
			    teste = verificarOrdemAlfabetica();
			    if (teste == 1) {
			        printf("\nTa em ordem alfabetica.");
			    } else {
			        printf("\nNao ta em ordem alfabetica.");
			    }
			    break;
			case 7:
				printf("Encerrando o programa...");
				break;
			default:
				printf("\nOpcao invalida. Escolha um numero valido de opcao.");
		}
	} while(opcao != 7);
}
