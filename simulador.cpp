#include <emscripten/emscripten.h>
#include <vector>
#include <string>
#include <random>

using namespace std;


string mensagemFinal = "";

extern "C" {

    EMSCRIPTEN_KEEPALIVE
    const char* executar_sorteio(int quantidadeOpcoes) {
        vector<string> respostas = {
            "ir desenhar", "ir treinar", "ir beber agua", "ir lavar a louça"
        };

        random_device rd;
        mt19937 gerador(rd());

        uniform_int_distribution<int> sorteio(1, 100);
        int resultado = sorteio(gerador);

        uniform_int_distribution<int> respsort(0, 3);
        int resp = respsort(gerador);

        if (resultado <= 70) {
            
            uniform_int_distribution<int> opcaoSorteada(0, quantidadeOpcoes - 1);
            int escolha = opcaoSorteada(gerador);
            mensagemFinal = "OPCAO:" + to_string(escolha);
        }
        else if (resultado <= 90) {
           
            mensagemFinal = "Decidimos que: você deveria ir dormir!";
        }
        else {
            
            mensagemFinal = "Rejeitamos suas opções! Você deveria " + respostas[resp];
        }

        return mensagemFinal.c_str();
    }

}
