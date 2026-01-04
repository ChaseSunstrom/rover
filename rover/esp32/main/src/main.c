#include "esp_event.h"
#include "esp_http_server.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "nvs_flash.h"

#define GPIO_OUT_W1TS_REG (*(volatile uint32_t *)0x3FF44008)
#define GPIO_OUT_W1TC_REG (*(volatile uint32_t *)0x3FF4400C)
#define GPIO_ENABLE_REG (*(volatile uint32_t *)0x3FF44020)
#define GPIO_OUT_REG (*(volatile uint32_t *)0x3FF44004)

#define LED_PIN 4

static int led_state = 0;

// Toggle LED and return HTML page
static esp_err_t root_handler(httpd_req_t *req) {
  led_state = !led_state;

  if (led_state) {
    GPIO_OUT_W1TS_REG = (1 << LED_PIN);
  } else {
    GPIO_OUT_W1TC_REG = (1 << LED_PIN);
  }

  char html[256];
  snprintf(html, sizeof(html),
           "<html><body>"
           "<h1>ESP32 Bare Metal</h1>"
           "<p>LED is %s</p>"
           "<a href=\"/\"><button>Toggle LED</button></a>"
           "</body></html>",
           led_state ? "ON" : "OFF");

  httpd_resp_send(req, html, strlen(html));
  return ESP_OK;
}

static void start_webserver(void) {
  httpd_config_t config = HTTPD_DEFAULT_CONFIG();
  httpd_handle_t server = NULL;

  if (httpd_start(&server, &config) == ESP_OK) {
    httpd_uri_t root = {
        .uri = "/",
        .method = HTTP_GET,
        .handler = root_handler,
    };
    httpd_register_uri_handler(server, &root);
  }
}

static void wifi_event_handler(void *arg, esp_event_base_t base, int32_t id,
                               void *data) {
  if (base == WIFI_EVENT && id == WIFI_EVENT_STA_START) {
    esp_wifi_connect();
  } else if (base == WIFI_EVENT && id == WIFI_EVENT_STA_DISCONNECTED) {
    esp_wifi_connect(); // Reconnect
  } else if (base == IP_EVENT && id == IP_EVENT_STA_GOT_IP) {
    ip_event_got_ip_t *event = (ip_event_got_ip_t *)data;
    printf("Got IP: " IPSTR "\n", IP2STR(&event->ip_info.ip));
    start_webserver();
  }
}

void wifi_init(void) {
  nvs_flash_init();
  esp_netif_init();
  esp_event_loop_create_default();
  esp_netif_create_default_wifi_sta();

  wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
  esp_wifi_init(&cfg);

  esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, wifi_event_handler,
                             NULL);
  esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, wifi_event_handler,
                             NULL);

  wifi_config_t wifi_cfg = {
      .sta =
          {
              .ssid = "YourSSID",         // ← Change this
              .password = "YourPassword", // ← Change this
          },
  };

  esp_wifi_set_mode(WIFI_MODE_STA);
  esp_wifi_set_config(WIFI_IF_STA, &wifi_cfg);
  esp_wifi_start();
}

void app_main(void) {
  GPIO_ENABLE_REG |= (1 << LED_PIN);
  GPIO_OUT_W1TC_REG = (1 << LED_PIN); // Start off

  wifi_init();

  // Keep main alive
  while (1) {
    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}
