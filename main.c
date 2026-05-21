#include <stdio.h>

int main() {

    char placa[3][8];
    float bateria[3];
    int carregando[3];
    int potencia[3];
    int tipo[3];
    int horario[3];
    float tarifa[3];
    float custoFinal[3];
    float tempoCarga[3];
    int horas[3];
    int minutos[3];
    int quantidadeVeiculos;
    int i;
    int totalPotencia = 0;

    printf("Quantidade de veiculos para carregar (maximo 3): ");
    scanf("%d", &quantidadeVeiculos);

    if(quantidadeVeiculos > 3) {
        quantidadeVeiculos = 3;
        printf("Limite maximo permitido: 3 veiculos\n\n");
    }

    for(i = 0; i < quantidadeVeiculos; i++) {
        printf("=== Veiculo %d ===\n", i + 1);

printf("Numero da placa (exemplo: ABC1D23): ");

while(1) {
    scanf("%s", placa[i]);
    if(

        (
            (placa[i][0] >= 'A' && placa[i][0] <= 'Z') ||
            (placa[i][0] >= 'a' && placa[i][0] <= 'z')
        ) &&

        (
            (placa[i][1] >= 'A' && placa[i][1] <= 'Z') ||
            (placa[i][1] >= 'a' && placa[i][1] <= 'z')
        ) &&

        (
            (placa[i][2] >= 'A' && placa[i][2] <= 'Z') ||
            (placa[i][2] >= 'a' && placa[i][2] <= 'z')
        ) &&

        (placa[i][3] >= '0' && placa[i][3] <= '9') &&

        (
            (placa[i][4] >= 'A' && placa[i][4] <= 'Z') ||
            (placa[i][4] >= 'a' && placa[i][4] <= 'z')
        ) &&

        (placa[i][5] >= '0' && placa[i][5] <= '9') &&
        (placa[i][6] >= '0' && placa[i][6] <= '9') &&

        placa[i][7] == '\0'
    ) {
        break;
    } else {
        printf("Placa invalida! Use o formato ABC1D23\n");
        printf("Digite novamente: ");
    }
}

        printf("Tipo do veiculo (1 = Carro / 2 = Moto): ");
while(scanf("%d", &tipo[i]) != 1 || (tipo[i] != 1 && tipo[i] != 2)) {
    printf("Valor invalido! Digite 1 para Carro ou 2 para Moto: ");
    while(getchar() != '\n');
}

        printf("Nivel da bateria: ");
        while(scanf("%f", &bateria[i]) != 1) {
            printf("Valor invalido! Digite apenas numeros.\n");
            while(getchar() != '\n');
            printf("Nivel da bateria: ");
        }

        printf("Carregando? (1 = SIM / 0 = NAO): ");
while(scanf("%d", &carregando[i]) != 1 || (carregando[i] != 1 && carregando[i] != 0)) {
    printf("Valor invalido! Digite 1 para SIM ou 0 para NAO: ");
    while(getchar() != '\n');
}

        if(carregando[i] == 1) {
            printf("Potencia de carga (kW): ");
while(scanf("%d", &potencia[i]) != 1 || potencia[i] <= 0) {
    printf("Valor invalido! Digite uma potencia maior que 0: ");
    while(getchar() != '\n');
}
            if(potencia[i] > 60) {

                printf("LIMITE DE POTENCIA ATINGIDO!\n");
                printf("Potencia ajustada para 60 kW\n\n");

                potencia[i] = 60;
            }
            totalPotencia = totalPotencia + potencia[i];

            printf("Horario atual (0 a 23): ");
while(scanf("%d", &horario[i]) != 1 || horario[i] < 0 || horario[i] > 23) {
    printf("Valor invalido! Digite um horario entre 0 e 23: ");
    while(getchar() != '\n');
}

            if(horario[i] >= 18 && horario[i] <= 22) {
                tarifa[i] = 1.50;
            } else {
                tarifa[i] = 0.80;
            }
            if(tipo[i] == 1) {
                tarifa[i] = tarifa[i] + 0.50;
            } else if(tipo[i] == 2) {
                tarifa[i] = tarifa[i] - 0.20;
            }
            if(totalPotencia > 100) {

                tarifa[i] = tarifa[i] + 0.50;
            }


            tempoCarga[i] = (100 - bateria[i]) / potencia[i];
            horas[i] = (int)tempoCarga[i];
            minutos[i] = (tempoCarga[i] - horas[i]) * 60;
            custoFinal[i] = tempoCarga[i] * potencia[i] * tarifa[i];


            printf("\n");
            printf("=== INTEGRACAO OCPP/MODBUS ===\n");

            printf("Enviando dados da sessao...\n");

            printf("[OCPP] STATUS = START_TRANSACTION\n");

            printf("[MODBUS] PLACA = %s\n", placa[i]);

            printf("[MODBUS] POTENCIA = %d kW\n", potencia[i]);

            printf("[MODBUS] BATERIA = %.1f%%\n", bateria[i]);

            printf("[MODBUS] TARIFA = R$ %.2f\n", tarifa[i]);

            printf("[OCPP] STATUS = CHARGING\n");

            printf("Dados enviados com sucesso.\n");

            printf("Recebendo resposta da estacao...\n");

            printf("[OCPP RESPONSE] TRANSACTION_ACCEPTED\n");

            printf("Sessao iniciada com sucesso.\n\n");

        } else {

            potencia[i] = 0;
            tarifa[i] = 0;
            custoFinal[i] = 0;
            tempoCarga[i] = 0;
            horas[i] = 0;
            minutos[i] = 0;
        }

        printf("\n");
    }

    printf("===== RELATORIO =====\n");

    for(i = 0; i < quantidadeVeiculos; i++) {

        printf("\nVeiculo %d\n", i + 1);

        printf("Placa: %s\n", placa[i]);

        if(tipo[i] == 1) {

            printf("Tipo: Carro\n");

        } else {

            printf("Tipo: Moto\n");
        }

        printf("Bateria: %.1f%%\n", bateria[i]);

        if(carregando[i] == 1) {

            printf("Status: Carregando\n");

            printf("Potencia: %d kW\n", potencia[i]);

            printf("Tempo estimado de carga: %d horas e %d minutos\n", horas[i], minutos[i]);

            printf("Tarifa aplicada: R$ %.2f\n", tarifa[i]);

            printf("Custo final: R$ %.2f\n", custoFinal[i]);

        } else {

            printf("Status: Desconectado\n");
        }
    }

    printf("\nPotencia total utilizada: %d kW\n", totalPotencia);

    return 0;
}
