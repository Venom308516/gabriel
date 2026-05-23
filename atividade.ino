class Armazem {
Atuadores atuadores;
SistemaAlarme alarme;

void configurarPinos() {
  pinMode(CAPACITIVO, INPUT);
  pinMode(INDUTIVO, INPUT);
  pinMode(OTICO, INPUT);

  pinMode(ESTEIRA, OUTPUT);
  pinMode(ATUADOR1, OUTPUT);
  pinMode(ATUADOR2, OUTPUT);

  pinMode(RESETARMAZEMMETAL, INPUT);
  pinMode(RESETARMAZEMBRANCO, INPUT);
  pinMode(RESETARMAZEMPRETO, INPUT);

  pinMode(ALARME, OUTPUT);

  digitalWrite(ESTEIRA, HIGH);
}

void setup() {
  configurarPinos();
}

void loop() {
  if (sensores.detectarItem()) {

    String tipoItem = sensores.identificarItem();

    bool disponivel = false;

    if (tipoItem == "metal") {
      disponivel = armazemMetal.possuiEspaco();
    }
    else if (tipoItem == "branco") {
      disponivel = armazemBranco.possuiEspaco();
    }
    else {
      disponivel = armazemPreto.possuiEspaco();
    }

    if (disponivel) {
      atuadores.transportar(tipoItem);
    }
    else {
      alarme.tocar(
        tipoItem,
        armazemMetal,
        armazemBranco,
        armazemPreto
      );
    }

    digitalWrite(ESTEIRA, HIGH);
  }
}