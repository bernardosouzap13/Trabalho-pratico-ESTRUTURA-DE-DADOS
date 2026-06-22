#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <windows.h>

using namespace std;

struct Departamento {
    int codigo;
    string nome;
    string palavrasChave[5];
};

vector<Departamento> carregarDados(string nomeArquivo) {
    vector<Departamento> departamentos;
    ifstream arquivo(nomeArquivo);
    
    if (!arquivo.is_open()) {
        cout << "Erro ao abrir o arquivo!" << endl;
        return departamentos;
    }
    
    string linha;
    while (getline(arquivo, linha)) {
        if (linha.empty()) continue;
        
        stringstream ss(linha);
        Departamento dept;
        
        ss >> dept.codigo;

        ss >> dept.nome;

        for (int i = 0; i < 5; i++) {
            if (!(ss >> dept.palavrasChave[i])) {
                dept.palavrasChave[i] = "";
            }
        }
        
        departamentos.push_back(dept);
    }
    
    arquivo.close();
    return departamentos;
}

void pesquisarPorPalavra(vector<Departamento>& departamentos) {
    string palavra;
    cout << "\nDigite a palavra-chave para pesquisar: ";
    cin >> palavra;
    
    bool encontrado = false;
    
    for (const auto& dept : departamentos) {
        for (int i = 0; i < 5; i++) {
            if (dept.palavrasChave[i] == palavra) {
                cout << "\n=== RESULTADO ===" << endl;
                cout << "Código: " << dept.codigo << endl;
                cout << "Departamento: " << dept.nome << endl;
                cout << "Palavras-chave: ";
                for (int j = 0; j < 5; j++) {
                    cout << dept.palavrasChave[j];
                    if (j < 4) cout << " ";
                }
                cout << endl;
                encontrado = true;
                break;
            }
        }
        if (encontrado) break;
    }
    
    if (!encontrado) {
        cout << "\nNenhum departamento encontrado com a palavra: " << palavra << endl;
    }
}

void pesquisarPorDepartamento(vector<Departamento>& departamentos) {
    string nome;
    cout << "\nDigite o nome do departamento para pesquisar: ";
    cin >> nome;
    
    bool encontrado = false;
    
    for (const auto& dept : departamentos) {
        if (dept.nome == nome) {
            cout << "\n=== RESULTADO ===" << endl;
            cout << "Código: " << dept.codigo << endl;
            cout << "Departamento: " << dept.nome << endl;
            cout << "Palavras-chave: ";
            for (int i = 0; i < 5; i++) {
                cout << dept.palavrasChave[i];
                if (i < 4) cout << " ";
            }
            cout << endl;
            encontrado = true;
            break;
        }
    }
    
    if (!encontrado) {
        cout << "\nNenhum departamento encontrado com o nome: " << nome << endl;
    }
}

void exibirTodos(vector<Departamento>& departamentos) {
    cout << "\n=== TODOS OS DEPARTAMENTOS ===" << endl;
    for (const auto& dept : departamentos) {
        cout << "\nCódigo: " << dept.codigo << endl;
        cout << "Departamento: " << dept.nome << endl;
        cout << "Palavras-chave: ";
        for (int i = 0; i < 5; i++) {
            cout << dept.palavrasChave[i];
            if (i < 4) cout << " ";
        }
        cout << endl;
    }
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    string nomeArquivo = "dados.txt";
    vector<Departamento> departamentos = carregarDados(nomeArquivo);
    
    if (departamentos.empty()) {
        cout << "Falha ao carregar os departamentos!" << endl;
        return 1;
    }
    
    cout << "Departamentos carregados com sucesso!" << endl;
    cout << "Total de departamentos: " << departamentos.size() << endl;
    
    int opcao = 0;
    while (true) {
        cout << "\n===== MENU PRINCIPAL =====" << endl;
        cout << "1. Pesquisar por palavra-chave" << endl;
        cout << "2. Pesquisar por departamento" << endl;
        cout << "3. Exibir todos os departamentos" << endl;
        cout << "4. Sair" << endl;
        cout << "Escolha uma opção: ";
        cin >> opcao;
        
        switch (opcao) {
            case 1:
                pesquisarPorPalavra(departamentos);
                break;
            case 2:
                pesquisarPorDepartamento(departamentos);
                break;
            case 3:
                exibirTodos(departamentos);
                break;
            case 4:
                cout << "\nPrograma finalizado!" << endl;
                return 0;
            default:
                cout << "\nOpção inválida!" << endl;
        }
    }
    
    return 0;
}
