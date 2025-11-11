//Projeto feito por Daniel Mota de Souza e Marcella de Oliveira 
#include <iostream>
using namespace std;
const int MAX_VERTICES = 15;

class TabelaHash {
  private:
    static const int MAX = 15;

    struct No {
        //pergunta = guarada a pergunta , valor resposta é o quanto que a questão da de dinheiro, dificuldade é o nível da pergunta(de 1 a 3)
        int chave;
        string tipo_pergunta;// 1 = código faltando, 2 = pergunta de conceito, 3= pergunta de usos de software
        string pergunta;
        char resposta; // 'a', 'b', 'c', 'd'
        int dificuldade;// Questões fáceis (1)valem 10.000, médias (2) 50.000 e difíceis (3) 100.000
        No* prox;
    };

    No* tabelaHash[MAX];

    int funcaoHash(int chave) {
        return chave;
        
    }

  public:
    TabelaHash() {
        for (int i = 0; i < MAX; i++) {
            tabelaHash[i] = NULL;
        }
    }

    void inserir(int chave, string tipo_pergunta, int dificuldade , string pergunta,char resposta) {
        int posicao = funcaoHash(chave);
        No* temp = tabelaHash[posicao];
        while (temp != NULL) {
            if (temp->chave == chave) {
                temp->tipo_pergunta = tipo_pergunta;
                temp->pergunta = pergunta;
                temp->resposta = resposta;
                temp->dificuldade = dificuldade;
                return;
            }
            temp = temp->prox;
        }
        No* novo = new No;
        novo->chave = chave;
        novo->pergunta = pergunta;
        novo->resposta = resposta;
        novo->tipo_pergunta = tipo_pergunta;   
        novo->dificuldade = dificuldade;
        novo->prox = tabelaHash[posicao];
        tabelaHash[posicao] = novo;
    }
 
    string buscarPergunta(int chave) {
        int posicao = funcaoHash(chave);
        No* temp = tabelaHash[posicao];
        while (temp != NULL) {
            if (temp->chave == chave) {
                return temp->pergunta;
            }
            temp = temp->prox;
        }
        return "Não encontrado";
    }

    string buscarTipo(int chave) {
        int posicao = funcaoHash(chave);
        No* temp = tabelaHash[posicao];
        while (temp != NULL) {
            if (temp->chave == chave) {
                return temp->tipo_pergunta;
            }
            temp = temp->prox;
        }
        return "Não encontrado";
    }
    int buscarDificuldade(int chave) {
        int posicao = funcaoHash(chave);
        No* temp = tabelaHash[posicao];
        while (temp != NULL) {
            if (temp->chave == chave) {
                return temp->dificuldade;
            }
            temp = temp->prox;
        }
        return -1;
    }
    int buscarResposta(int chave) {
        int posicao = funcaoHash(chave);
        No* temp = tabelaHash[posicao];
        while (temp != NULL) {
            if (temp->chave == chave) {
                return temp->resposta;
            }
            temp = temp->prox;
        }
        return -1;
    }



    void remover(int chave) {
        int posicao = funcaoHash(chave);
        No* temp = tabelaHash[posicao];
        No* ant = NULL;
        while (temp != NULL) {
            if (temp->chave == chave) {
                if (ant == NULL) {
                    tabelaHash[posicao] = temp->prox;
                } else {
                    ant->prox = temp->prox;
                }
                delete temp;
                return;
            }
            ant = temp;
            temp = temp->prox;
        }
    }

    void mostrarTabela() {
        for (int i = 0; i < MAX; i++) {
            cout << i << " --> ";
            No* temp = tabelaHash[i];
            while (temp != NULL) {
                cout << "(" << temp->chave << ", " << temp->pergunta << ") ";
                temp = temp->prox;
            }
            cout << endl;
        }
    }
};
class Grafo {
  private:
    int numVertices;                          
    int matrizAdj[MAX_VERTICES][MAX_VERTICES]; 
    int vertices[MAX_VERTICES];               

  public:
    Grafo(int n, int perguntas[]) {
        if (n > MAX_VERTICES) {
            numVertices = MAX_VERTICES;
        } else {
            numVertices = n;
        }

        for (int i = 0; i < numVertices; i++) {
            for (int j = 0; j < numVertices; j++) {
                matrizAdj[i][j] = 0;
            }
        }

        for (int i = 0; i < numVertices; i++) {
            vertices[i] = perguntas[i];
        }
    }

    void adicionarAresta(int v1, int v2, int peso) { //peso vai ser a dificuldade da pergunta, se ele acertar, ele ganha o valor baseado na dificuldade
        if (v1 >= 0 && v1 < numVertices && v2 >= 0 && v2 < numVertices && peso > 0) {
            matrizAdj[v1][v2] = peso;
        //    matrizAdj[v2][v1] = peso; //Como existe jogo de ida e jogo de volta, o grafo é direcionado, portanto, remover esta linha
        }
    }

    void mostrarMatriz() { 
        cout << "\nMatriz de Adjacências:" << endl;

        cout << "       ";
        for (int j = 0; j < numVertices; j++) {
            cout << vertices[j] << "   ";
        }
        cout << endl;

        for (int i = 0; i < numVertices; i++) {
            cout << vertices[i] << "  ";
            for (int j = 0; j < numVertices; j++) {
                cout << "  " << matrizAdj[i][j] << "  ";
            }
            cout << endl;
        }
    }

    void mostrarVertices() {
        cout << "\nVértices:" << endl;
        for (int i = 0; i < numVertices; i++) {
            cout << i << " -> " << vertices[i] << endl;
        }
    }
    //funcao para escolher o próximo caminho baseado na resposta do jogador
    int escolhaCaminho(int pergunta_atual, bool acertou) {
        int i_maior = -1, i_menor = 999;
        int p_dificil = -1, p_facil = -1;
        for (int i = 0; i < MAX_VERTICES ; i++) {
            if(matrizAdj[pergunta_atual][i] > 0){
                if(matrizAdj[pergunta_atual][i] > i_maior){
                    i_maior = matrizAdj[pergunta_atual][i];
                    cout<<"i_maior: "<< i_maior << endl;//DEBUG
                    p_dificil = i;
                    cout<<"p_dificil: "<< p_dificil << endl;//DEBUG
                    
                }
                if(matrizAdj[pergunta_atual][i] < i_menor){
                    i_menor = matrizAdj[pergunta_atual][i];
                    cout<<"i_menor: "<< i_menor << endl;//DEBUG
                    p_facil = i;
                    cout<<"p_facil: "<< p_facil << endl;//DEBUG
                    
                }
                
            }
        }

        if(acertou && p_dificil != -1){
            cout<<"Escolhendo pergunta dificil: "<< p_dificil << endl;//DEBUG
            return p_dificil ;
        }else if (!acertou && p_facil != -1) {
            cout<<"Escolhendo pergunta facil: "<< p_facil << endl;//DEBUG
            return p_facil ;
        }else{
            return 0;
        }
    }

    int pesoAresta(int v1, int v2) { //Alterar para retornar o placar (string)
        if (v1 >= 0 && v1 < numVertices && v2 >= 0 && v2 < numVertices) {
            return matrizAdj[v1][v2];
        }
        return -1; //não encontrado
    }

    int indiceVertice(int pergunta) {
        for (int i = 0; i < numVertices; i++) {
            if (vertices[i] == pergunta) {
                return i;
            }
        }
        return -1; //não encontrado
    }

    int grauVertice(int indice) { 
        if (indice < 0 || indice >= numVertices) {
            return -1;
        }

        int grau = 0;
        for (int j = 0; j < numVertices; j++) {
            if (matrizAdj[indice][j] > 0) {
                grau++;
            }
        }
        return grau;
    }
};



int main()
{
    TabelaHash perguntas;
    //perguntas.inserir(ID, tipo["COD", "CONC", "SOFT"], dificuldade[1,2,3]"texto formatado com \\n certinho", 'resposta');
    // perguntas de código
    perguntas.inserir(1, "COD", 1, "Considerando o código em SQL a seguir, complete a consulta para selecionar apenas os produtos com preço maior que 100:\n\nSELECT nome, preco\nFROM produtos\nWHERE _______________;\n\nAlternativas:\n\na) preco > 100\nb) preco < 100\nc) nome > 100\nd) preco = 100", 'A');
    perguntas.inserir(2, "COD", 1, "lista = [5, 10, 15, 20, 25]\nsoma = 0\nfor i in range(0, 3):\n    soma += lista[i]\nprint(soma)\n\nQual valor será exibido ao final da execução?\n\nA) 15\nB) 30\nC) 45\nD) 50\nE) 60", 'C');
    perguntas.inserir(3, "COD", 2, "O código em C++ deve empilhar um novo elemento no topo da pilha. Há um X faltando que precisa ser substituído pela opção correta.\n\n#include <iostream>\nusing namespace std;\n\nint main() {\n    int pilha[5];\n    int topo = -1;\n\n    int valor = 10;\n\n    if (topo < 4) {\n        topo++;\n        X;\n        cout << \"Elemento empilhado: \" << valor;\n    } else {\n        cout << \"Pilha cheia!\";\n    }\n}\n\nA) pilha[topo] = valor;\nB) topo = pilha[valor];\nC) valor = pilha[topo];\nD) pilha[valor] = topo;\nE) topo = valor;", 'A');
    perguntas.inserir(4, "COD", 2, "let count = 0;\nfor (let i = 0; i < 3; i++) {\n    for (let j = 2; j >= 0; j--) {\n        if (i === j) count += 2;\n        else count += 1;\n    }\n}\nconsole.log(count);\n\nQual o valor final de count?\n\nA) 9\nB) 10\nC) 11\nD) 12\nE) 13", 'D');
    perguntas.inserir(5, "COD", 3, "#include <iostream>\nusing namespace std;\n\nstruct Node {\n    int data;\n    Node* next;\n};\n\nbool buscar(Node* head, int x) {\n    Node* atual = head;\n    while (atual != nullptr) {\n        if (______________) // Complete a condição para encontrar o elemento\n            return true;\n        atual = atual->next;\n    }\n    return false;\n}\n\nAlternativas:\n\na) atual->data == x \nb) atual->next == x\nc) atual == x\nd) atual->data != x", 'A');

    // perguntas sobre conceitos
    perguntas.inserir(6, "CONC", 1, "Qual das opções abaixo **representa um dos principais valores do Manifesto Ágil**?\n\nA) Processos e ferramentas acima de indivíduos e interações.\nB) Seguir um plano acima de responder a mudanças.\nC) Contrato rígido com o cliente acima de colaboração.\nD) Indivíduos e interações acima de processos e ferramentas.\nE) Documentação completa acima de software em funcionamento.", 'D');
    perguntas.inserir(7, "CONC", 1, "Qual das opções abaixo representa a principal característica de uma fila (queue) em estruturas de dados?\n\nA) Inserção e remoção de elementos em qualquer posição.\nB) Último a entrar, primeiro a sair (LIFO).\nC) Primeiro a entrar, primeiro a sair (FIFO).\nD) Elementos ordenados automaticamente por valor.\nE) Todos os elementos ocupam posições fixas na memória.", 'C');
    perguntas.inserir(8, "CONC", 2, "Em programação orientada a objetos, qual das opções abaixo melhor descreve o conceito de polimorfismo?\n\nA) A capacidade de um objeto assumir diferentes formas ou comportamentos.\nB) A herança de atributos de uma classe pai para uma classe filha.\nC) A criação de objetos que não podem ser modificados.\nD) A ocultação dos detalhes internos de um objeto.\nE) A execução de métodos apenas em tempo de compilação.", 'A');
    perguntas.inserir(9, "CONC", 2, "Em linguagens de programação, qual das alternativas descreve corretamente uma função recursiva?\n\nA) Uma função que não retorna valores\nB) Uma função que chama a si mesma\nC) Uma função usada apenas para inicializar variáveis\nD) Uma função que só pode ser chamada uma vez\nE) Uma função que não aceita parâmetros.", 'B');
    perguntas.inserir(10, "CONC", 3, "Qual dos seguintes algoritmos é mais indicado para ordenar grandes volumes de dados de forma eficiente em tempo médio O(n log n)?\n\nA) Bubble Sort\nB) Selection Sort\nC) Quick Sort\nD) Insertion Sort\nE) Linear Search.", 'C');

    // perguntas sobre software
    perguntas.inserir(11, "SOFT", 1, "No uso do **GitHub**, qual é a **principal função de um “pull request”**?\n\nA) Criar um novo repositório remoto.\nB) Solicitar que suas alterações sejam revisadas e mescladas em outro branch.\nC) Clonar um repositório de outro usuário.\nD) Excluir um branch que não está sendo usado.\nE) Baixar o código mais recente do repositório remoto.", 'B');
    perguntas.inserir(12, "SOFT", 1, "No Git, qual comando é usado para baixar as alterações do repositório remoto e atualizar o branch local?\n\nA) git pull\nB) git clone\nC) git fetch\nD) git push\nE) git merge", 'A');
    perguntas.inserir(13, "SOFT", 2, "Qual a principal função de uma IDE (Integrated Development Environment)?\n\nA) Armazenar código em repositórios remotos.\nB) Fornecer um ambiente completo para escrever, depurar e testar código.\nC) Executar apenas scripts de banco de dados.\nD) Gerenciar versões de arquivos de texto.\nE) Criar apenas interfaces gráficas.", 'B');
    perguntas.inserir(14, "SOFT", 2, "Qual das opções representa um framework JavaScript popular para construção de interfaces web?\n\nA) Django\nB) Flask\nC) React\nD) PostgreSQL\nE) Git", 'C');
    perguntas.inserir(15, "SOFT", 3, "Em HTML5, qual elemento é mais adequado para conteúdo que deve ser identificado como rodapé do documento ou de uma seção?\n\nA) <footer>\nB) <aside>\nC) <main>\nD) <article>\nE) <section>", 'A');

    //lista com o numero de perguntas e id
    int num_perguntas[15] = {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15};

    Grafo caminho(15,num_perguntas);
    //caminho.adicionarAresta(pergunta1, pergunta2, dificuldade da próxima pergunta);
    //rodada 1
    caminho.adicionarAresta(1, 3, 2);//da pergunta 1 para a 2, a dificuldade da próxima pergunta é 2
    caminho.adicionarAresta(1, 6, 1);//errado
    //rodada 2
    caminho.adicionarAresta(3, 5, 3);//certa
    caminho.adicionarAresta(3, 7, 1);//errado
    caminho.adicionarAresta(6, 13, 2);//certa
    caminho.adicionarAresta(6, 2, 1);//errado
    //rodada 3
    caminho.adicionarAresta(5, 9, 2);//errado
    caminho.adicionarAresta(5, 15, 3);//certa
    caminho.adicionarAresta(7,8,2);//certa
    caminho.adicionarAresta(7,11,1);//errado
    caminho.adicionarAresta(13,15, 3);//certa
    caminho.adicionarAresta(13 ,10, 1);//errado
    caminho.adicionarAresta(2, 14, 2);//certa
    caminho.adicionarAresta(2,10,1);//errado
    //rodada 4
    caminho.adicionarAresta(9, 15, 3);//certa
    caminho.adicionarAresta(9,6,2);//errado
    caminho.adicionarAresta(11,8,2);//certa
    caminho.adicionarAresta(11,6,1);//errado
    caminho.adicionarAresta(8,15,3);//certa
    caminho.adicionarAresta(8,10,2);//errado
    caminho.adicionarAresta(15,4,2);//errado
    caminho.adicionarAresta(10,4,1);//certa
    caminho.adicionarAresta(10,12,1);//errado
    caminho.adicionarAresta(14,15,2);//certo
    caminho.adicionarAresta(14,12,1);//errado

    

    string nome;
    cout << "Bem vindo ao jogo while(!rico)! \nPara comerçar, digite seu nome:" << endl;
    cin >> nome;
    cout << "Olá " << nome << "! Aperte enter para começar." << endl;
    cin.ignore();
    cin.get();

    //deverar guardar o dinheiro armazenado do jogador, a cada pergunta correta, ele ganha um multiplicador para aumentar o quanto ele vai receber de uma questatão, a cada questão acertada é +0.5 no multiplicador
    // exemplo: se a questão vale 10.000 mas ele já acertou 2 questões, ele vai ganhar ele 10.000 * 2.0 = 20.000  e assim por diante
    //Variáveis que vai guardar o estado do jogo
    int p_atual = 1; //pergunta atual
    int rodada = 1;
    int erros = 0;
    char resposta;
    float multiplicador = 1;
    float dinheiro = 0;
    bool rico = false, resposta_certa = false;

    while(!rico){
        cout << "\n------------------------" << endl;
        cout << "Rodada Atual: " << rodada << endl;


        // sistema para checar o tipo de pergunta
        if(perguntas.buscarTipo(p_atual) == "COD"){
            cout << "Tipo de pergunta: Código faltando" << endl;
        }else if(perguntas.buscarTipo(p_atual) == "CONC"){
            cout << "Tipo de pergunta: Pergunta de conceito" << endl;
        }else if(perguntas.buscarTipo(p_atual) == "SOFT"){
            cout << "Tipo de pergunta: Pergunta de usos de software" << endl;
        }
        if(perguntas.buscarDificuldade(p_atual) == 1){
            cout << "Dificuldade: Fácil (20.000)" <<" Multiplicador por acertos: "<< multiplicador<<" Valor dessa rodada: "<< 20000 * multiplicador << endl;
        }else if(perguntas.buscarDificuldade(p_atual) == 2){
            cout << "Dificuldade: Média (100.000)" <<" Multiplicador por acertos: "<< multiplicador<<" Valor dessa rodada: "<< 100000 * multiplicador << endl;
        }else if(perguntas.buscarDificuldade(p_atual) == 3){
            cout << "Dificuldade: Difícil (200.000)" <<" Multiplicador por acertos: "<< multiplicador<<" Valor dessa rodada: "<< 200000 * multiplicador << endl;
        }
        cout << perguntas.buscarPergunta(p_atual) << endl;

        cin >> resposta;
        resposta  = toupper(resposta); //converter para maiúscula para facilitar a comparação
        cout << "\033[2J\033[1;1H";
 

        if(resposta == perguntas.buscarResposta(p_atual) ){
            resposta_certa = true;
            cout << "Certa Reposta!" << endl;
            //adicionar dinheiro baseado na dificuldade e multiplicador
            if(perguntas.buscarDificuldade(p_atual) == 1){
                dinheiro += 20000 * multiplicador;
            }else if(perguntas.buscarDificuldade(p_atual) == 2){
                dinheiro += 100000 * multiplicador;
            }else if(perguntas.buscarDificuldade(p_atual) == 3){
                dinheiro += 200000 * multiplicador;
            }
            cout << "Você agora tem R$" << dinheiro << endl;
            multiplicador += 0.5;
            cout << "Seu multiplicador agora é: " << multiplicador << endl;
            //avançar para a próxima pergunta mais dificil
            p_atual = caminho.escolhaCaminho(p_atual, resposta_certa);
           //avançar através das conexões do grafo

        }else{
            resposta_certa = false;
            cout << "Resposta Errada!" <<endl;
            //Tirar o  dinheiro baseado na dificuldade e resetar o multiplicador
            if(perguntas.buscarDificuldade(p_atual) == 1){
                dinheiro -= dinheiro/2;
            }else if(perguntas.buscarDificuldade(p_atual) == 2){
                dinheiro -= dinheiro/2 ;
            }else if(perguntas.buscarDificuldade(p_atual) == 3){
                dinheiro -= dinheiro/2 ;
            }
            if(dinheiro < 0) dinheiro = 0; 

            cout << "Você agora tem R$" << dinheiro <<" e seu multiplicador foi resetado"<< endl;
            multiplicador = 1;
            //avançar para a próxima pergunta mais facil
            p_atual = caminho.escolhaCaminho(p_atual, resposta_certa);
           //avançar através das conexões do grafo
           erros++;

        }
        
        
        if(p_atual == 0){
            cout << "Fim de jogo!\nDinheiro final: R$" << dinheiro<<"\nObrigado por jogar!!!" << endl;
            rico = true;
            break;
        }

        //finalizar o jogo
        if(dinheiro == 1000000){
            rico = true;
            cout << "Parabéns " << nome << "! Você alcançou 1.000.000 e se tornou rico!" << endl;

        }else rodada++;
    }
    return 0;
}