#include <stdio.h>
#include <stdlib.h>
#include "fila.h"

Fila f;

void inicializar() {
	f.inicio = NULL;
	f.final = NULL;
}

int verificarVazia() {
	if (f.final == NULL)
		return 1;
	return 0;
}

void inserir(int dado) {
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
			printf("\t%d", aux->dado);
		}
	} else {
		//se estiver vazia, informa o usuario
		printf("A fila estah vazia.");
	}
}

int remover() {
    //verificar se a fila nao estah vazia
	if (!verificarVazia()) {
        //cria variavel que vai apontar para o noh a ser removido
		No *aux = NULL;
        //cria variavel para guardar o dado do noh a ser removido
		int removido;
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


//Funcoes para testes automatizados
void emitirResultado(int resultado) {
	if(resultado) 
		printf("\nGREEN: Passou!");
	else printf("\nRED: Nao passou!");
}

void testar1_VaziaFila(){
	printf("\nTeste 1: Este teste irah verificar a fila vazia");
	inicializar();
	if(verificarVazia()) {
		emitirResultado(1);
	} else emitirResultado(0);
}

void testar3_RemoverFila(){
	int removido = 0;
	printf("\nTeste 3: Este teste irah tentar remover de uma fila vazia");
	inicializar();
	removido = remover();
	if(verificarVazia())
		emitirResultado(1);
	else emitirResultado(0);
}

void testar4_RemoverFila(int quant){
	int removido = 0, i, numeros[quant];
	printf("\nTeste 4: Este teste irah inserir %d elemento na fila e remove-lo, deixando a fila vazia", quant);
	for(i = 0; i < quant; i++)
		numeros[i] = i+1;
	
	inicializar();
	for(i = 0; i < quant; i++) {
		inserir(numeros[i]);
	}
	
	for(i = 0;  i < quant; i++) {
		removido = remover();
		if(removido != numeros[i]) {
			emitirResultado(0);
			return;
		}
	}
	//verifica se a fila ficou vazia
	if(verificarVazia())
		emitirResultado(1);
	else emitirResultado(0);
}

