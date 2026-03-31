# 🚛 ESP32 Event Video Upload Pipeline

Projeto embarcado baseado em **ESP32-S3** para captura, gerenciamento e envio de eventos de vídeo para um backend remoto via HTTP.

---

## 📌 Visão Geral

Este projeto simula um sistema real de **detecção de eventos em campo**, onde um dispositivo embarcado:

1. Monitora um evento (ex: áudio acima do limite)
2. Identifica o momento do evento
3. Associa um vídeo correspondente armazenado localmente (SD Card)
4. Envia o vídeo para um backend remoto
5. Garante que o mesmo evento não seja enviado duas vezes

---

## 🧠 Conceito do Sistema

O sistema segue uma arquitetura modular:

```
[ Audio Monitor ]
        ↓
[ Event Detection ]
        ↓
[ Event Manager ]
        ↓
[ SD Card (vídeo já gravado) ]
        ↓
[ HTTP Chunk Uploader ]
        ↓
[ Backend (FastAPI / Node) ]
```

---

## 🧩 Componentes

### 📡 `wifi_manager`

Responsável por:

* Conexão WiFi (STA)
* Gerenciamento de rede

---

### 💾 `sd_manager`

Responsável por:

* Montagem do SD Card (SPI)
* Listagem de arquivos
* Leitura em chunks
* Obtenção do tamanho do arquivo

---

### 🎙️ `audio_monitor`

Simulação de detecção de evento:

* Emula trigger baseado em "nível de áudio alto"
* Pode ser substituído por I2S/microfone real

---

### 🧠 `event_manager`

Responsável por:

* Gerar `event_id` baseado em timestamp
* Montar path do vídeo
* Evitar reenvio duplicado
* Marcar eventos como enviados

Formato do ID:

```
Event_DD_MM_YYYY_HH_MM_SS
```

---

### 🌐 `http_uploader_chunk`

Responsável por:

* Envio de vídeo em múltiplos chunks
* Comunicação HTTP com backend
* Inclusão de headers e form-data

---

### 🔁 `event_pipeline`

Orquestra todo o fluxo:

* Aguarda evento
* Processa evento
* Envia vídeo
* Retorna para standby

---

## 🌿 Branch: `event_pipeline_upload`

Esta branch implementa o fluxo completo de ponta a ponta com:

### ✅ Funcionalidades

* Simulação de evento de áudio
* Uso de vídeo pré-existente no SD Card
* Upload via HTTP em chunks
* Estrutura compatível com backend Node/FastAPI
* Proteção contra reenvio do mesmo evento
* Loop contínuo (standby → evento → envio → standby)

---

## 🎬 Fluxo de Execução

1. Sistema inicializa WiFi
2. Monta SD Card
3. Entra em modo standby
4. Evento de áudio é detectado (simulado)
5. Sistema:

   * Gera ou usa `event_id`
   * Localiza vídeo no SD
   * Valida tamanho
6. Vídeo é enviado em múltiplos chunks
7. Evento é marcado como enviado
8. Sistema retorna para standby

---

## 📁 Estrutura do Vídeo

O sistema espera arquivos no seguinte formato:

```
/sdcard/Event_DD_MM_YYYY_HH_MM_SS.mp4
```

Exemplo:

```
/sdcard/Event_18_03_2026_13_45_22.mp4
```

---

## 🌍 Backend (Referência)

### Endpoint utilizado:

```
POST /upload-chunk
```

---

### 📦 Headers

| Header         | Descrição             |
| -------------- | --------------------- |
| x-chunk-number | Índice do chunk atual |
| x-total-chunks | Total de chunks       |
| x-file-id      | ID do arquivo         |

---

### 📨 Form-data

| Campo     | Tipo   | Descrição               |
| --------- | ------ | ----------------------- |
| deviceId  | string | ID do dispositivo       |
| addressId | string | ID do endereço/local    |
| dateTime  | string | Timestamp do evento     |
| filename  | string | Nome do arquivo         |
| chunk     | file   | Dados binários do vídeo |

---

## 📊 Chunking

* Tamanho típico: **4096 bytes**
* Exemplo:

  * Vídeo: ~2.6MB
  * Total chunks: ~657

---

## ⚙️ Configuração

### WiFi

Definido diretamente no código:

```c
#define WIFI_SSID "SEU_SSID"
#define WIFI_PASS "SUA_SENHA"
```

---

### Servidor

```c
#define SERVER_URL "http://<IP>:8000/upload-chunk"
```

---

## 🚀 Como Rodar

### 1. Backend

```bash
uvicorn main:app --host 0.0.0.0 --port 8000
```

---

### 2. ESP32

```bash
idf.py build
idf.py flash monitor
```

---

## 🧪 Logs esperados

```
AUDIO EVENT DETECTED
Event ID: Event_18_03_2026_13_45_22
Starting chunk upload...
Chunk 1/XXX enviado
...
Upload completo
Returning to STANDBY
```

---

## ⚠️ Observações

* O sistema atual usa **simulação de evento**
* O vídeo já deve existir no SD Card
* Não há captura real de áudio ou vídeo ainda

---

## 🔮 Próximos Passos

* 🎤 Integração com microfone real (I2S)
* 🎥 Captura de vídeo embarcada
* 🔁 Retry automático de chunks
* 💾 Persistência em NVS
* 📡 Buffer offline (store & forward)
* 📶 Reconexão automática WiFi

---

## 👨‍💻 Autor

Projeto desenvolvido por **Felipe Oliveira**
Foco em sistemas embarcados, IoT e telemetria inteligente.

---

## 📄 Licença

MIT License
