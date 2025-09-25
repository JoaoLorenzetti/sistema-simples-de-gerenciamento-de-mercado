#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>

typedef struct{
    int codigo;
    char nome[30];
    float preco;
}Produto;

typedef struct{
    Produto produto;
    int quantidade;
}Carrinho;

void infoProduto(Produto prod);
void menu();
void cadastrarProduto();
void ListarProduto();
void VizualizarCarrinho();
Produto pegarProdutoPorCodigo(int codigo);
int *TemNoCarrinho(int codigo);
void FecharPedido();
void ComprarProduto();

static int contador_Produto = 0;
static int contador_Carrinho = 0;
static Carrinho carrinho[50];
static Produto produtos[50];

int main(){
    
    menu();

    return 0;
}

void infoProduto(Produto prod){
    printf("Código: %d \nNome: %s \nPreço: %.2f\n", prod.codigo, strtok(prod.nome, "\n"), prod.preco);

}

void menu(){

    printf("========================================\n");
    printf("============== Bem vindo ===============\n");
    printf("============== JMarket =================\n");

    printf("\nSelecione uma opção abaixo: ");
    printf("\n1 - Cadastrar produto");
    printf("\n2 - Listar produto");
    printf("\n3 - Comprar produto");
    printf("\n4 - Vizualizar Carrinho");
    printf("\n5 - Fechar pedido");
    printf("\n6 - Sair");


    int opcao;
    scanf("%d", &opcao);
    getchar();

    switch (opcao)
    {
    case 1:
        cadastrarProduto();
        break;
    
    case 2:
        ListarProduto();
        break;
    
    case 3:
        ComprarProduto();
        break;
    
    case 4:
       VizualizarCarrinho();
       break;

    case 5:
        FecharPedido();
        break;

    case 6:
        printf("\nVolte Sempre!!");
        Sleep(2);
        exit(0);

    default:
        printf("\nOpção Inválida!");
        Sleep(2);
        menu();
        break;
    }

}

void ComprarProduto(){

    if(contador_Produto > 0){
        printf("\nInforme o código do produto que deseja adicionar ao carrinho.");

        printf("\n================ Produtos Disponiveis ====================");
        for(int i = 0; i < contador_Produto; i++){
            infoProduto(produtos[i]);
            printf("\n----------------------");
            Sleep(1);
        }

        int codigo;
        scanf("%d", &codigo);
        getchar();

        int tem_mercado = 0;
        for(int i = 0; i <contador_Produto; i++){
            if(produtos[i].codigo == codigo){
                tem_mercado = 1;

                if(contador_Carrinho > 0){
                    int *retorno = TemNoCarrinho(codigo);

                    if(retorno[0] == 1){
                        carrinho[retorno[1]].quantidade++;
                        printf("\nAumentei a quantidade do produto %s já existente no carrinho.", strtok(carrinho[retorno[1]].produto.nome, "\n"));
                        Sleep(2);
                        menu();
                    }else{
                        Produto p = pegarProdutoPorCodigo(codigo);
                        carrinho[contador_Carrinho].produto = p;
                        carrinho[contador_Carrinho].quantidade = 1;
                        contador_Carrinho++;
                        printf("\nO produto %s foi adicionado ao carrinho", strtok(p.nome, "\n"));
                        Sleep(2);
                        menu();
                    }
                }else{
                    Produto p = pegarProdutoPorCodigo(codigo);
                    carrinho[contador_Carrinho].produto = p;
                    carrinho[contador_Carrinho].quantidade = 1;
                    contador_Carrinho++;
                    printf("\nO produto %s foi adicionado ao carrinho", strtok(p.nome, "\n"));
                    Sleep(2);
                    menu();
                }
                
            }

        }

        if(tem_mercado < 1){
            printf("\nNão foi encontrado o produto com codigo %d", codigo);
            Sleep(2);
            menu();
        }

    }else{
        printf("\nAinda não existem produtos para vender.");
        Sleep(2);
        menu();
    }

}

void cadastrarProduto(){

    printf("\nCadastro de Produto");
    printf("=====================\n");

    printf("\nInforme o nome do Produto: ");
    fgets(produtos[contador_Produto].nome, 30, stdin);

    printf("\nInforme o preço do produto: ");
    scanf("%f", &produtos[contador_Produto].preco);

    printf("\nO produto foi cadastrado com sucesso!", strtok(produtos[contador_Produto].nome, "\n"));

    produtos[contador_Produto].codigo = (contador_Produto + 1);
    contador_Produto++;


}

void ListarProduto(){

    if(contador_Produto > 0){

        printf("\nListagem de produtos: ");
        printf("\n----------------------");
        for(int i = 0; i < contador_Produto; i++){
            infoProduto(produtos[i]);
            printf("\n-------------------");
            Sleep(1);
        }

    }else{
        printf("\nNão temos ainda produtos cadastrados!");
    }
 

}

void VizualizarCarrinho(){

    if(contador_Carrinho > 0){

        printf("\nProdutos do carrinho: ");
        printf("\n----------------------");
        for(int i = 0; i < contador_Carrinho; i++){
            infoProduto(carrinho[i].produto);
            printf("\nQuantidade: %d\n", carrinho[i].quantidade);
            printf("\n---------------------");
            Sleep(1); 

        }


    }else{
        printf("\nNão temos produtos ainda no carrinho!");
    }

}

Produto pegarProdutoPorCodigo(int codigo){
    Produto p;
    for(int i; i < contador_Produto; i++){
        if(produtos[i].codigo == codigo){
            p = produtos[i];
        }
    }

   return p;
}

int *TemNoCarrinho(int codigo){

    int static retorno[] = {0, 0};
    for(int i = 0; i , contador_Carrinho; i++){
        if(carrinho[i].produto.codigo == codigo){
            retorno[0] = 1; //tem o produto com esse codigo no carrinho
            retorno[1] = i; //o indice do produto no carrinho

        }
    }

    return retorno;

}

void FecharPedido(){
    if(contador_Carrinho > 0){
        float valorTotal = 0.0;
        printf("\nProdutos do Carrinho");
        printf("\n--------------------");
        for(int i = 0; i< contador_Carrinho; i++){
            Produto p = carrinho[i].produto;
            int quantidade = carrinho[i].quantidade;
            valorTotal += p.preco * quantidade;
            infoProduto(p);
            printf("\nQuantidade: %d", quantidade);
            printf("\n--------------------------");
            Sleep(1);
        }

        printf("Sua fatura é R$: %.2f", valorTotal);

        //limpar carrinho
        contador_Carrinho = 0;
        printf("\nObrigado pela preferencia!!");
        Sleep(5);
        menu();

    }else{
        printf("\nVoce nao tem nenhum produto no carrinho ainda!");
        Sleep(3);
        menu();
    }


}