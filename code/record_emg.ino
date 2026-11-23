/*
  Circuito BLUEY - Adquisición sEMG en tiempo real (1 canal)
  --------------------------------------------------------------
  - Un timer de HARDWARE dispara el muestreo cada 500 us (2000 Hz).
  - Cada muestra se envía por USB a la computadora; el ESP32 no guarda
    nada, así que la duración de la grabación no tiene límite.
  - El script adquirir.py controla la grabación, muestra las indicaciones,
    aplica los filtros digitales y escribe los CSV.

  Formato que envía (una línea por muestra):
      contador,valor
    contador: 0..65535 (vuelve a 0 al llegar a 65535). Si salta, faltan muestras.
    valor:    lectura cruda del ADC de 12 bits (0..4095)
  Las líneas de mensajes empiezan con '#'.

  Comandos (los manda adquirir.py automáticamente):
    i   iniciar envío de muestras
    p   parar
    h   información del equipo

  Pines:
    - ESP32 clásico (pruebas): GPIO25 (ADC2; funciona mientras no se use WiFi).
    - ESP32-S3 DevKitC-1: el S3 no tiene GPIO25; usa un pin del ADC1 (GPIO1 a GPIO10).
      Cambia ADC_PIN_S3 al pin donde conecten la señal.
*/

#include <Arduino.h>

#if defined(CONFIG_IDF_TARGET_ESP32S3)
  #define ADC_PIN_S3  4            
  #define ADC_PIN     ADC_PIN_S3
#else
  #define ADC_PIN     25           
#endif

#define FS_HZ        2000
#define PERIODO_US   500           
#define BAUDIOS      921600
#define RB           4096          
struct Muestra { uint16_t seq; uint16_t val; };

static Muestra rb[RB];
static volatile uint32_t head = 0;      
static volatile uint32_t tail = 0;       
static volatile uint16_t seq  = 0;       
static volatile uint32_t perdidas = 0;
static volatile bool activo = false;

static hw_timer_t *timerHW = nullptr;
static TaskHandle_t tareaADC = nullptr;

// ---------- Interrupción del timer de hardware ----------
void IRAM_ATTR alTick() {
  BaseType_t despertar = pdFALSE;
  vTaskNotifyGiveFromISR(tareaADC, &despertar);
  if (despertar) portYIELD_FROM_ISR();
}

// ---------- Tarea de muestreo (prioridad máxima, núcleo 0) ----------
static void tareaMuestreo(void *) {
  for (;;) {
    uint32_t ticks = ulTaskNotifyTake(pdTRUE, portMAX_DELAY);   
    if (!activo || ticks == 0) continue;

    // Si se acumuló más de un tick, los anteriores se pierden y el contador lo refleja
    uint16_t s = seq + (uint16_t)(ticks - 1);
    if (ticks > 1) perdidas = perdidas + (ticks - 1);
    seq = s + 1;

    uint32_t h = head;
    if (h - tail >= RB) { perdidas = perdidas + 1; continue; }  // buffer lleno
    rb[h & (RB - 1)].val = (uint16_t)analogRead(ADC_PIN);
    rb[h & (RB - 1)].seq = s;
    __sync_synchronize();
    head = h + 1;
  }
}

// ---------- Timer ----------
static void configurarTimer() {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  timerHW = timerBegin(1000000);                 // 1 MHz -> 1 tick = 1 us
  timerAttachInterrupt(timerHW, &alTick);
  timerAlarm(timerHW, PERIODO_US, true, 0);      // cada 500 us, autorrecarga
  timerStop(timerHW);
#else
  timerHW = timerBegin(0, 80, true);             // 80 MHz / 80 = 1 MHz
  timerAttachInterrupt(timerHW, &alTick, true);
  timerAlarmWrite(timerHW, PERIODO_US, true);
#endif
}

static void arrancarTimer() {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  timerRestart(timerHW);
  timerStart(timerHW);
#else
  timerWrite(timerHW, 0);
  timerAlarmEnable(timerHW);
#endif
}

static void detenerTimer() {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  timerStop(timerHW);
#else
  timerAlarmDisable(timerHW);
#endif
}

// ---------- Comandos ----------
static void info() {
  Serial.printf("# info chip=%s pin=%d fs=%d periodo_us=%d adc_bits=12\n",
                ESP.getChipModel(), ADC_PIN, FS_HZ, PERIODO_US);
}

static void iniciar() {
  detenerTimer();
  activo = false;
  ulTaskNotifyTake(pdTRUE, 0);           
  head = 0; tail = 0; seq = 0; perdidas = 0;
  Serial.println("# inicio");
  Serial.flush();
  activo = true;
  arrancarTimer();
}

static void parar() {
  activo = false;
  detenerTimer();
  tail = head;                           
  Serial.printf("\n# fin perdidas=%lu\n", (unsigned long)perdidas);
}

static void atenderSerie() {
  if (!Serial.available()) return;
  String l = Serial.readStringUntil('\n');
  l.trim();
  if (l == "i") iniciar();
  else if (l == "p") parar();
  else if (l == "h") info();
}

void setup() {
  Serial.setTxBufferSize(8192);
  Serial.begin(BAUDIOS);
  Serial.setTimeout(20);

  analogReadResolution(12);
  analogSetPinAttenuation(ADC_PIN, ADC_11db);   
  analogRead(ADC_PIN);

  xTaskCreatePinnedToCore(tareaMuestreo, "adc_semg", 4096, nullptr,
                          configMAX_PRIORITIES - 1, &tareaADC, 0);
  configurarTimer();

  Serial.println("# Circuito BLUEY - sEMG en tiempo real");
  info();
  Serial.println("# Para grabar usa adquirir.py desde la terminal (con el Monitor Serie cerrado).");
}

void loop() {
  atenderSerie();

  static char out[1024];
  size_t len = 0;
  while (tail != head && len < sizeof(out) - 16) {
    Muestra m = rb[tail & (RB - 1)];
    tail = tail + 1;
    len += snprintf(out + len, sizeof(out) - len, "%u,%u\n", m.seq, m.val);
  }
  if (len) Serial.write((const uint8_t *)out, len);
  else delay(1);
}