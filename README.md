# Leitura de Sensor DHT com ESP32-S3 (Wokwi + ESP-IDF)

Este projeto demonstra a leitura de temperatura e umidade usando um sensor DHT22 (simulando DHT11) e um ESP32-S3. O desenvolvimento foi feito utilizando o framework nativo ESP-IDF e a simulação rodou através da extensão do Wokwi integrada ao VS Code.

## 🛠 Tecnologias e Ferramentas
* **Placa:** ESP32-S3 DevKitC
* **Sensor:** DHT22 (Compatível com DHT11)
* **Linguagem:** C
* **Framework:** ESP-IDF
* **Simulador:** Wokwi

---

## 📋 Pré-requisitos e Configuração do Ambiente

Para compilar e simular este projeto na sua máquina, você precisará do seguinte ambiente configurado no **Visual Studio Code**:

1. **VS Code:** Editor de código base.
2. **Extensão ESP-IDF (Espressif):** Necessária para compilar o código em C para o microcontrolador. Requer a instalação prévia das ferramentas do ESP-IDF (compilador, Python, CMake, Ninja).
3. **Extensão Wokwi Simulator:** Necessária para rodar a simulação do circuito integrado ao VS Code sem a necessidade de hardware físico. Requer uma conta gratuita e a ativação da licença do Wokwi.

---

## 📂 Estrutura do Projeto e Função dos Arquivos

Abaixo está a organização das pastas e arquivos do repositório, junto com a responsabilidade de cada um:

```text
├── CMakeLists.txt        # Configuração principal do CMake para a construção do projeto ESP-IDF.
├── diagram.json          # Arquivo do Wokwi que define o circuito visual (componentes e ligações dos fios).
├── wokwi.toml            # Arquivo de configuração do Wokwi que indica onde encontrar os binários (.bin e .elf) compilados para rodar a simulação.
├── README.md             # Documentação do projeto.
└── main/
    ├── CMakeLists.txt    # Configuração do CMake específica para a pasta 'main', listando os arquivos fonte (.c) que devem ser compilados.
    └── main.c            # Código fonte principal em C. Contém a lógica de inicialização, leitura do protocolo 1-Wire do sensor e impressão no monitor serial.
```

## 📸 Demonstração do Funcionamento

![Simulação no Wokwi e Monitor Serial](simulacao_dht.png)

*(O terminal exibindo a inicialização nativa do ESP32 e a leitura contínua do sensor).*
