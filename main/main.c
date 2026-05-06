#include <stdio.h>
#include <unistd.h> // Para a função simples de sleep()
#include "driver/gpio.h"
#include "esp_timer.h"
#include "esp_rom_sys.h" 

#define DHT_PIN 4 // O pino de dados (SDA) do DHT conectado ao GPIO 4

// Função nativa para ler o protocolo do sensor DHT
static int read_dht(float *temperature, float *humidity) {
    uint8_t data[5] = {0, 0, 0, 0, 0};

    // 1. Envia sinal de Start
    gpio_set_direction(DHT_PIN, GPIO_MODE_OUTPUT);
    gpio_set_level(DHT_PIN, 0);
    esp_rom_delay_us(20000); 
    gpio_set_level(DHT_PIN, 1);
    esp_rom_delay_us(30);    
    gpio_set_direction(DHT_PIN, GPIO_MODE_INPUT);

    // 2. Aguarda a resposta do sensor DHT
    int timeout = 0;
    while(gpio_get_level(DHT_PIN) == 1) { if(timeout++ > 100) return -1; esp_rom_delay_us(1); }
    timeout = 0;
    while(gpio_get_level(DHT_PIN) == 0) { if(timeout++ > 100) return -1; esp_rom_delay_us(1); }
    timeout = 0;
    while(gpio_get_level(DHT_PIN) == 1) { if(timeout++ > 100) return -1; esp_rom_delay_us(1); }

    // 3. Lê os 40 bits de dados (5 bytes)
    for (int i = 0; i < 40; i++) {
        timeout = 0;
        while(gpio_get_level(DHT_PIN) == 0) { if(timeout++ > 100) return -1; esp_rom_delay_us(1); }
        
        uint32_t t_start = esp_timer_get_time();
        
        timeout = 0;
        while(gpio_get_level(DHT_PIN) == 1) { if(timeout++ > 100) return -1; esp_rom_delay_us(1); }
        
        // Se o sinal ficou em nível alto por mais de 40us, o bit é 1
        if ((esp_timer_get_time() - t_start) > 40) {
            data[i / 8] |= (1 << (7 - (i % 8)));
        }
    }

    // 4. Verifica o Checksum de integridade e converte os valores
    if (data[4] == ((data[0] + data[1] + data[2] + data[3]) & 0xFF)) {
        *humidity = ((data[0] << 8) | data[1]) / 10.0;
        
        int temp_raw = (data[2] & 0x7F) << 8 | data[3];
        *temperature = temp_raw / 10.0;
        
        // Verifica se a temperatura é negativa
        if (data[2] & 0x80) {
            *temperature *= -1;
        }
        return 0; // Sucesso
    }
    
    return -1; // Erro de Checksum
}

void app_main(void) {
    printf("Iniciando leitura do Sensor DHT...\n");
    
    float temperature = 0;
    float humidity = 0;

    while (1) {
        // Exemplo bem simples com if/else e print
        if (read_dht(&temperature, &humidity) == 0) {
            printf("Temperatura: %.1f °C | Umidade: %.1f %%\n", temperature, humidity);
        } else {
            printf("Falha na leitura do sensor. Tentando novamente...\n");
        }
        
        // Delay simples de 2 segundos
        sleep(2); 
    }
}