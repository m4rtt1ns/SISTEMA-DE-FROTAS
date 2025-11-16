#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_FROTA 50
#define ESTADO_DISPONIVEL 1
#define ESTADO_EM_USO 2
#define ESTADO_EM_MANUTENCAO 3

typedef struct {
    char placa[8];
    char modelo[50];
    int num_viagens;
    double km_total;
    int estado;
} Veiculo;

void limparBufferEntrada() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void lerString(char *str, int tamanho) {
    fgets(str, tamanho, stdin);
    str[strcspn(str, "\n")] = 0;
}

int buscarIndicePorPlaca(Veiculo frota[], int total_veiculos, char placa_busca[]) {
    for (int i = 0; i < total_veiculos; i++) {
        if (strcmp(frota[i].placa, placa_busca) == 0) {
            return i;
        }
    }
    return -1;
}

const char* getNomeEstado(int estado) {
    switch (estado) {
        case ESTADO_DISPONIVEL:
            return "Disponível";
        case ESTADO_EM_USO:
            return "Em uso";
        case ESTADO_EM_MANUTENCAO:
            return "Em manutenção";
        default:
            return "Inválido";
    }
}

void imprimirVeiculo(Veiculo v) {
    printf("----------------------------------------\n");
    printf("Placa:         %s\n", v.placa);
    printf("Modelo:        %s\n", v.modelo);
    printf("Estado:        %s\n", getNomeEstado(v.estado));
    printf("Viagens:       %d\n", v.num_viagens);
    printf("KM Total:      %.2f km\n", v.km_total);
    printf("----------------------------------------\n");
}

void cadastrarVeiculo(Veiculo frota[], int *total_veiculos) {
    printf("\n--- 1. Cadastrar Novo Veículo ---\n");

    if (*total_veiculos >= MAX_FROTA) {
        printf("ERRO: A frota está cheia! (Máx: %d veículos)\n", MAX_FROTA);
        return;
    }

    char nova_placa[8];
    printf("Digite a placa (ex: ABC1234): ");
    lerString(nova_placa, 8);

    if (buscarIndicePorPlaca(frota, *total_veiculos, nova_placa) != -1) {
        printf("ERRO: Placa '%s' já cadastrada!\n", nova_placa);
        return;
    }

    Veiculo novo_veiculo;
    strcpy(novo_veiculo.placa, nova_placa);

    printf("Digite o modelo (ex: Van Sprinter): ");
    lerString(novo_veiculo.modelo, 50);

    novo_veiculo.estado = ESTADO_DISPONIVEL;
    novo_veiculo.num_viagens = 0;
    novo_veiculo.km_total = 0.0;

    frota[*total_veiculos] = novo_veiculo;
    (*total_veiculos)++;

    printf("SUCESSO: Veículo %s (%s) cadastrado!\n", novo_veiculo.placa, novo_veiculo.modelo);
}

void listarVeiculos(Veiculo frota[], int total_veiculos) {
    printf("\n--- 2. Listar Todos os Veículos (%d cadastrados) ---\n", total_veiculos);

    if (total_veiculos == 0) {
        printf("Nenhum veículo cadastrado na frota.\n");
        return;
    }

    for (int i = 0; i < total_veiculos; i++) {
        imprimirVeiculo(frota[i]);
    }
}

void buscarVeiculo(Veiculo frota[], int total_veiculos) {
    printf("\n--- 3. Buscar Veículo por Placa ---\n");
    if (total_veiculos == 0) {
        printf("Nenhum veículo cadastrado para buscar.\n");
        return;
    }

    char placa_busca[8];
    printf("Digite a placa a ser buscada: ");
    lerString(placa_busca, 8);

    int indice = buscarIndicePorPlaca(frota, total_veiculos, placa_busca);

    if (indice == -1) {
        printf("ERRO: Veículo com placa '%s' não encontrado.\n", placa_busca);
    } else {
        printf("Veículo encontrado:\n");
        imprimirVeiculo(frota[indice]);
    }
}

void registrarSaida(Veiculo frota[], int total_veiculos) {
    printf("\n--- 4. Registrar Saída para Viagem ---\n");
    char placa_busca[8];
    printf("Digite a placa do veículo que sairá: ");
    lerString(placa_busca, 8);

    int indice = buscarIndicePorPlaca(frota, total_veiculos, placa_busca);

    if (indice == -1) {
        printf("ERRO: Veículo com placa '%s' não encontrado.\n", placa_busca);
        return;
    }

    if (frota[indice].estado == ESTADO_DISPONIVEL) {
        frota[indice].estado = ESTADO_EM_USO;
        printf("SUCESSO: Saída do veículo %s registrada. Estado: Em uso.\n", frota[indice].placa);
    } else if (frota[indice].estado == ESTADO_EM_USO) {
        printf("ERRO: Veículo %s já está 'Em uso'.\n", frota[indice].placa);
    } else {
        printf("ERRO: Veículo %s está 'Em manutenção' e não pode sair.\n", frota[indice].placa);
    }
}

void registrarRetorno(Veiculo frota[], int total_veiculos) {
    printf("\n--- 5. Registrar Retorno de Viagem ---\n");
    char placa_busca[8];
    printf("Digite a placa do veículo que retornou: ");
    lerString(placa_busca, 8);

    int indice = buscarIndicePorPlaca(frota, total_veiculos, placa_busca);

    if (indice == -1) {
        printf("ERRO: Veículo com placa '%s' não encontrado.\n", placa_busca);
        return;
    }

    if (frota[indice].estado == ESTADO_EM_USO) {
        double km_viagem;
        printf("Digite a quilometragem percorrida nesta viagem: ");
        scanf("%lf", &km_viagem);
        limparBufferEntrada();

        if (km_viagem < 0) {
            printf("ERRO: Quilometragem não pode ser negativa.\n");
            return;
        }

        frota[indice].estado = ESTADO_DISPONIVEL;
        frota[indice].num_viagens++;
        frota[indice].km_total += km_viagem;

        printf("SUCESSO: Retorno do veículo %s registrado.\n", frota[indice].placa);
        printf("Viagens atualizadas: %d | KM Total atualizado: %.2f km\n",
               frota[indice].num_viagens, frota[indice].km_total);
    } else {
        printf("ERRO: Veículo %s não pode retornar, pois não está 'Em uso'.\n", frota[indice].placa);
        printf("Estado atual: %s.\n", getNomeEstado(frota[indice].estado));
    }
}

void enviarManutencao(Veiculo frota[], int total_veiculos) {
    printf("\n--- 6. Enviar Veículo para Manutenção ---\n");
    char placa_busca[8];
    printf("Digite a placa do veículo: ");
    lerString(placa_busca, 8);

    int indice = buscarIndicePorPlaca(frota, total_veiculos, placa_busca);

    if (indice == -1) {
        printf("ERRO: Veículo com placa '%s' não encontrado.\n", placa_busca);
        return;
    }

    if (frota[indice].estado == ESTADO_DISPONIVEL || frota[indice].estado == ESTADO_EM_USO) {
        frota[indice].estado = ESTADO_EM_MANUTENCAO;
        printf("SUCESSO: Veículo %s enviado para manutenção.\n", frota[indice].placa);
    } else {
        printf("ERRO: Veículo %s já está 'Em manutenção'.\n", frota[indice].placa);
    }
}

void retornarManutencao(Veiculo frota[], int total_veiculos) {
    printf("\n--- 7. Retornar Veículo de Manutenção ---\n");
    char placa_busca[8];
    printf("Digite a placa do veículo: ");
    lerString(placa_busca, 8);

    int indice = buscarIndicePorPlaca(frota, total_veiculos, placa_busca);

    if (indice == -1) {
        printf("ERRO: Veículo com placa '%s' não encontrado.\n", placa_busca);
        return;
    }

    if (frota[indice].estado == ESTADO_EM_MANUTENCAO) {
        frota[indice].estado = ESTADO_DISPONIVEL;
        printf("SUCESSO: Veículo %s retornou da manutenção. Estado: Disponível.\n", frota[indice].placa);
    } else {
        printf("ERRO: Veículo %s não estava 'Em manutenção'.\n", frota[indice].placa);
    }
}

void gerarRelatorio(Veiculo frota[], int total_veiculos) {
    printf("\n--- 8. Relatório Final da Frota ---\n");

    if (total_veiculos == 0) {
        printf("Frota vazia. Nenhum dado para gerar relatório.\n");
        return;
    }

    int cont_disponivel = 0;
    int cont_em_uso = 0;
    int cont_manutencao = 0;
    double total_km_geral = 0.0;
    int total_viagens_geral = 0;

    int indice_mais_viagens = 0;
    int indice_maior_km = 0;

    for (int i = 0; i < total_veiculos; i++) {
        switch (frota[i].estado) {
            case ESTADO_DISPONIVEL: cont_disponivel++; break;
            case ESTADO_EM_USO: cont_em_uso++; break;
            case ESTADO_EM_MANUTENCAO: cont_manutencao++; break;
        }

        if (frota[i].num_viagens > frota[indice_mais_viagens].num_viagens) {
            indice_mais_viagens = i;
        }

        if (frota[i].km_total > frota[indice_maior_km].km_total) {
            indice_maior_km = i;
        }

        total_km_geral += frota[i].km_total;
        total_viagens_geral += frota[i].num_viagens;
    }

    printf("1. Quantidade de Veículos por Estado:\n");
    printf("   - Disponível:    %d\n", cont_disponivel);
    printf("   - Em uso:        %d\n", cont_em_uso);
    printf("   - Em manutenção: %d\n", cont_manutencao);
    printf("   - TOTAL:         %d\n", total_veiculos);
    printf("\n");

    printf("2. Veículo com Mais Viagens Realizadas:\n");
    printf("   Placa: %s, Modelo: %s, Viagens: %d\n",
           frota[indice_mais_viagens].placa,
           frota[indice_mais_viagens].modelo,
           frota[indice_mais_viagens].num_viagens);
    printf("\n");

    printf("3. Veículo com Maior Quilometragem Total:\n");
    printf("   Placa: %s, Modelo: %s, KM: %.2f km\n",
           frota[indice_maior_km].placa,
           frota[indice_maior_km].modelo,
           frota[indice_maior_km].km_total);
    printf("\n");

    printf("4. Média de Quilometragem por Viagem (Geral):\n");
    if (total_viagens_geral > 0) {
        double media_km_viagem = total_km_geral / (double)total_viagens_geral;
        printf("   %.2f km (Total KM: %.2f / Total Viagens: %d)\n",
               media_km_viagem, total_km_geral, total_viagens_geral);
    } else {
        printf("   Nenhuma viagem realizada na frota para calcular a média.\n");
    }
}

int main() {
    Veiculo frota[MAX_FROTA];
    int total_veiculos = 0;
    int opcao = 0;

    do {
        printf("\n=================================================\n");
        printf("    Sistema de Controle de Frota Rota Expressa     \n");
        printf("=================================================\n");
        printf("1. Cadastrar um novo veículo\n");
        printf("2. Listar todos os veículos\n");
        printf("3. Buscar veículo por placa\n");
        printf("4. Registrar saída para viagem\n");
        printf("5. Registrar retorno de viagem\n");
        printf("6. Enviar veículo para manutenção\n");
        printf("7. Retornar veículo de manutenção\n");
        printf("8. Encerrar e Gerar Relatório\n");
        printf("=================================================\n");
        printf("Escolha uma opção: ");

        scanf("%d", &opcao);
        limparBufferEntrada();

        switch (opcao) {
            case 1:
                cadastrarVeiculo(frota, &total_veiculos);
                break;
            case 2:
                listarVeiculos(frota, total_veiculos);
                break;
            case 3:
                buscarVeiculo(frota, total_veiculos);
                break;
            case 4:
                registrarSaida(frota, total_veiculos);
                break;
            case 5:
                registrarRetorno(frota, total_veiculos);
                break;
            case 6:
                enviarManutencao(frota, total_veiculos);
                break;
            case 7:
                retornarManutencao(frota, total_veiculos);
                break;
            case 8:
                gerarRelatorio(frota, total_veiculos);
                printf("\nEncerrando o sistema...\n");
                break;
            default:
                printf("\nERRO: Opção inválida! Por favor, escolha um número de 1 a 8.\n");
        }

    } while (opcao != 8);

    return 0;
}