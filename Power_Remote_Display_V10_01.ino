/*
  Power Remote Display V10.01
  *******************************

  Affiche la consommation  ou la surproduction de la maison en W et  Wh
  Capture les données du routeur ESP32  de F1ATB

  Versions 
  ********  
  Version 7.00_DISP Affiche la couleur des contrats Tempo
  Version 8.00_DISP  prends en compte les mots de passe avec caratères spéciaux pour le Wifi
  Version 9.00_DISP  est adapté pour le routeur photovoltaique version V9.xx et V10.xx
  Version 9.01_DISP efface le carré blanc du début et permet la programmation du ssid et password par le port série
  Version 10.00 Affiche une température et ouverture de Triac ou SSR
                Permet le choix des couleurs et de la présentation
  Version 10.01 Correction bug affichage de l'heure
  
  Détails sur :
  https://f1atb.fr  Section Domotique 

  F1ATB Janvier 2025
  GNU General Public License v3.0

*/

#define Version "10.01"
#define HOSTNAME "DISP-ESP32-"
#define CLE_Rom_Init 721234888


#define Taille_data 22

//Libraries

//WIFI à mettre avant autres bibliothèque
#include <WiFi.h>
#include <WiFiClient.h>
#include <ESPmDNS.h>
#include <WebServer.h>
#include <ArduinoOTA.h>  //Modification On The Air

//TFT Display
#include <TFT_eSPI.h>  // Graphics and font library for ST7735 driver chip
#include <SPI.h>
#include "Free_Fonts.h"
#include "EEPROM.h"
#include <esp_task_wdt.h>  //Pour un Watchdog





//Program routines
#include "pageHtmlConnect.h"
#include "pageHtmlMain.h"
#include "pageHtmlPara.h"
#include "pageHtmlCouleurs.h"
#include "pageHtmlOta.h"

//Watchdog de 36000 secondes. Le systeme se Reset si pas de dialoque avec la source. 10h compatible arrêt wifi la nuit pour certains
#define WDT_TIMEOUT_long 36000
#define WDT_TIMEOUT_short 180

unsigned long RMSextIP = 0;
String IPext = "0.0.0.0";
int PortExt = 80;

//WIFI
String ssid = "";
String password = "";
const char *ap_default_ssid;        // Mode Access point  IP: 192.168.4.1
const char *ap_default_psk = NULL;  // Pas de mot de passe en AP,
String hostname(HOSTNAME);


//PINS - GPIO
const int GPIO0 = 0;     //Bouton
const int GPIO35 = 35;   //Bouton
const int GPIO_IR = 33;  //Détecteur présence

//VARIABLES
int But0 = 1;
int But35 = 1;
bool AfficheurOn = true;
bool GoodIRpulse = true;
bool EnergieActiveValide = false;
String Heure;
int min10 = 0;                 //Compteur diaine minutes
String ES = String((char)27);  //ESC Separator
String FS = String((char)28);  //File Separator
String GS = String((char)29);  //Group Separator
String RS = String((char)30);  //Record Separator
String US = String((char)31);  //Unit Separator
String Source_data;
String LTARF = "";  //Option Tarifaire du Linky ou RTE
String STGE = "0";  //Option Tarifaire jour et lendemain etc en hexa
float Temperature = -125;
unsigned long Cle_ROM;
String data_[Taille_data];
int Imax = -1;
int Bug_Host = 0;
String RMS_Nom = "";
int refTemp = -1;
int selAct = -1;
String OuvertureAct = "";
String Hequiv = "";
int HouvertureAct = -1;
int choixAffi = 0;

//Paramètres électriques
float Tension_T, Intensite_T, PowerFactor_T, Frequence;
float Tension_M, Intensite_M, PowerFactor_M;
long Energie_T_Soutiree = 0;
long Energie_T_Injectee = 0;
long Energie_M_Soutiree = 0;
long Energie_M_Injectee = 0;
long EnergieJour_T_Injectee = 0;
long EnergieJour_M_Injectee = 0;
long EnergieJour_T_Soutiree = 0;
long EnergieJour_M_Soutiree = 0;
int PuissanceS_T, PuissanceS_M, PuissanceI_T, PuissanceI_M;
int PVAS_T, PVAS_M, PVAI_T, PVAI_M;
int Pva_valide;

//Variable sauvegardée pendant le Deep Sleep
RTC_DATA_ATTR int LastW = 0;
RTC_DATA_ATTR int idxDisp = 0;
RTC_DATA_ATTR int idxPw = 0;
RTC_DATA_ATTR int tabPw[240];  //tableau des puissances sur 40h


//Internal Timers
unsigned long startMillis;
unsigned long previousDataMillis;
unsigned long previousIRMillis;
unsigned long dureeAllumageMillis;

String SerialIn = "";

//Couleurs Display
int C16disp_Fond;
int C16disp_Texte;
int C16disp_Ligne;
int C16disp_Graph;
int C16disp_Ouvre;
int C16disp_W5000;
int C16disp_W_500;
int C16disp_W___0;
int C16disp_w_500;
int C16disp_w5000;
int C16disp_FondCourant;


unsigned long Cdisp_Fond = 0x00007F;
unsigned long Cdisp_Texte = 0xffffff;
unsigned long Cdisp_Ligne = 0x808080;
unsigned long Cdisp_Graph = 0xff0000;
unsigned long Cdisp_Ouvre = 0xffff00;
unsigned long Cdisp_W5000 = 0xff0000;
unsigned long Cdisp_W_500 = 0xff8000;
unsigned long Cdisp_W___0 = 0xaaaaaa;
unsigned long Cdisp_w_500 = 0x00ff80;
unsigned long Cdisp_w5000 = 0x7000ff;


//Couleurs pages Web
unsigned long Cweb_FondH = 0x000033;
unsigned long Cweb_FondM = 0x77b5fe;
unsigned long Cweb_Texte = 0xffffff;
unsigned long Cweb_FondS = 0xffffff;  //Saisie
unsigned long Cweb_TexteS = 0x000000;
unsigned long Cweb_FondB = 0x333333;  //Bouton
unsigned long Cweb_BordB = 0x8888aa;
unsigned long Cweb_TexteR = 0x000000;  //Rapport
unsigned long Cweb_FondR1 = 0xbbbbbb;
unsigned long Cweb_FondR2 = 0xdddddd;

//TFT
TFT_eSPI tft = TFT_eSPI();  // Invoke library, pins defined in User_Setup_Select.h
// WEB Server
WebServer server(80);  // Simple Web Server on port 80

esp_err_t ESP32_ERROR;
// SETUP
//*******
void setup() {
  esp_sleep_wakeup_cause_t source_reveil;
  source_reveil = esp_sleep_get_wakeup_cause();  //0= boot, 2=interruption capteur IR, 4 = interruption timer. Valeurs différentes de la doc Espressif ?

  startMillis = millis();
  Serial.begin(115200);
  Serial.println("Booting");

  AfficheurOn = true;
  dureeAllumageMillis = 10000;  //10s
  if (source_reveil == 4) {     //Reveil periodique
    AfficheurOn = false;
  }



  INIT_EEPROM();
  Cle_ROM = CLE_Rom_Init;
  unsigned long Rcle = LectureCle();
  Serial.println("cle : " + String(Rcle));
  if (Rcle == Cle_ROM) {  // Programme déjà executé
    LectureEnROM();
  } else {
  }
  InitGraph();

  delay(1000);
  Serial.println("Wake up : " + String(source_reveil));
  int IR = digitalRead(GPIO_IR);
  Serial.println("IR at wake up : " + String(IR));
  //Vide Serial
  int inbyte;
  while (Serial.available() > 0) {
    inbyte = Serial.read();
  }

  if (AfficheurOn) TraceWatt();

  // Configure WIFI
  // **************

  hostname += String(ESP.getEfuseMac() & 0xFFF);
  WiFi.hostname(hostname);
  Serial.println(hostname);
  ap_default_ssid = (const char *)hostname.c_str();
  // Check WiFi connection
  // ... check mode
  if (WiFi.getMode() != WIFI_STA) {
    WiFi.mode(WIFI_STA);
    delay(10);
  }
  WiFi.setSortMethod(WIFI_CONNECT_AP_BY_SIGNAL);
  WiFi.setScanMethod(WIFI_ALL_CHANNEL_SCAN);
  Serial.print("Version : ");
  Serial.println(Version);


  //WIFI
  if (ssid.length() > 0) {
    Serial.println("SSID:" + ssid);
    Serial.println("Pass:" + password);
    Serial.println("Wifi Begin : " + ssid);
    WiFi.begin(ssid.c_str(), password.c_str());
    while (WiFi.status() != WL_CONNECTED && (millis() - startMillis < 15000)) {  // Attente connexion au Wifi
      Serial.write('.');
      Serial.print(WiFi.status());
      delay(300);
    }
  }
  //Watchdog initialisation
      esp_task_wdt_deinit();
  //WIFI connecté ?
  if (WiFi.status() == WL_CONNECTED) {
    //MDNS.begin(hostname);
    if (source_reveil == 0) {
      
      // Task Watchdog configuration
      esp_task_wdt_config_t wdt_config = {
        .timeout_ms = WDT_TIMEOUT_long * 1000,            // Convertin ms
        .idle_core_mask = (1 << portNUM_PROCESSORS) - 1,  // Bitmask of all cores, https://github.com/espressif/esp-idf/blob/v5.2.2/examples/system/task_watchdog/main/task_watchdog_example_main.c
        .trigger_panic = true                             // Enable panic to restart ESP32
      };
      // WDT Init
      ESP32_ERROR = esp_task_wdt_init(&wdt_config);
      Serial.println("Last Reset : " + String(esp_err_to_name(ESP32_ERROR)));
      esp_task_wdt_add(NULL);  //add current thread to WDT watch

      
    }
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    Serial.println("Connected IP address: " + WiFi.localIP().toString() + " or <a href='http://" + hostname + ".local' >" + hostname + ".local</a>");
  } else {
    if (source_reveil == 0) {     
      // Task Watchdog configuration
      esp_task_wdt_config_t wdt_config = {
        .timeout_ms = WDT_TIMEOUT_short * 1000,            // Convertin ms . Durrée court si mode AP pour relacer si besoin
        .idle_core_mask = (1 << portNUM_PROCESSORS) - 1,  // Bitmask of all cores, https://github.com/espressif/esp-idf/blob/v5.2.2/examples/system/task_watchdog/main/task_watchdog_example_main.c
        .trigger_panic = true                             // Enable panic to restart ESP32
      }; 
      // WDT Init
      ESP32_ERROR = esp_task_wdt_init(&wdt_config);  
      Serial.println("Last Reset : " + String(esp_err_to_name(ESP32_ERROR)));
      esp_task_wdt_add(NULL);  //add current thread to WDT watch
  
    }
    Serial.println("Can not connect to WiFi station. Go into AP mode and STA mode.");
    // Go into software AP and STA modes.
    delay(100);
    WiFi.mode(WIFI_AP_STA);
    delay(10);
    WiFi.softAP(ap_default_ssid, ap_default_psk);
    Serial.print("Access Point Mode. IP address: ");
    Serial.println(WiFi.softAPIP());
    Serial.println("Par le port série vous pouvez définir le WIFI à utiliser par l'ESP32 en tapant les 3 commandes ci-dessous en remplaçant xxx par le bonne valeur :");
    Serial.println("ssid:xxx");
    Serial.println("password:xxx");
    Serial.println("restart");
    dureeAllumageMillis = 200000;  //200s
  }

  
      

  Init_Server();
  //Various Timers

  previousDataMillis = 0;
  previousIRMillis = millis();



  pinMode(GPIO0, INPUT);
  pinMode(GPIO35, INPUT);
  pinMode(GPIO_IR, INPUT_PULLUP);

  // Modification du programme par le Wifi  - OTA(On The Air)
  //***************************************************
  ArduinoOTA.setHostname((const char *)hostname.c_str());
  ArduinoOTA.begin();  //Mandatory

  //2 modes de Deep Sleep
  esp_sleep_enable_ext0_wakeup(GPIO_NUM_33, 1);  //Réveil si presence Infra Rouge passe à 1
  esp_sleep_enable_timer_wakeup(590000000);      //Réveil périodique en uS =10mn sans affichage pour avoir immediatement un résultat à afficher lors d'un reveil IR
  IR = digitalRead(GPIO_IR);
  Serial.println("IR à la fin du setup : " + String(IR));
  GoodIRpulse = true;
  if (source_reveil == 4 && IR == 1) GoodIRpulse = false;  //IR déclenché par le wifi. Perturbe la lecture de la puissance en veille écran eteint
  esp_task_wdt_reset();
  delay(1);
}

// LOOP
//******
void loop() {
  //Gestion des serveurs
  //********************
  ArduinoOTA.handle();
  server.handleClient();

  if (digitalRead(GPIO0) != But0) {  //Nouvelle page demandée
    But0 = digitalRead(GPIO0);
    if (But0 == 0) {
      idxDisp = (idxDisp + 1) % 4;
      tft.fillScreen(TFT_DARKGREY);
      Affichage();
      previousDataMillis = millis() - 2000;  // Accélerer l'appel au serveur de données
      previousIRMillis = millis();
      dureeAllumageMillis = 300000;
    }
  }
  if (digitalRead(GPIO35) != But35) {  //Nouvelle page demandée
    But35 = digitalRead(GPIO35);
    if (But35 == 0) {
      idxDisp = (idxDisp + 3) % 4;
      tft.fillScreen(TFT_DARKGREY);
      Affichage();
      previousDataMillis = millis() - 2000;  // Accélerer l'appel au serveur de données
      previousIRMillis = millis();
      dureeAllumageMillis = 300000;
    }
  }

  LireIR();

  if ((millis() - previousDataMillis >= 2000)) {
    int IR = digitalRead(GPIO_IR);

    Serial.println("IR loop : " + String(IR));
    Lecture_Puissance();  //Call Power Router for last data
    Serial.println(String(LastW) + " W");
    LectureAction();  //ouverture Triac ou SSR
    //Rafraichissement Affichage
    if (AfficheurOn && GoodIRpulse) Affichage();
    previousDataMillis = millis();
  }
  LireSerial();
  delay(2);
}





void LireIR() {  //Capteur Infra Rouge
  int IR = digitalRead(GPIO_IR);
  if (IR == 1) {  //Présence source de chaleur en mouvement
    previousIRMillis = millis();
    if (previousIRMillis > 40000) GoodIRpulse = true;
    if (GoodIRpulse) AfficheurOn = true;
  } else {
    GoodIRpulse = true;
  }


  if (millis() - previousIRMillis > dureeAllumageMillis) {  //Attente  pour pouvoir dialoguer par internet
    Serial.println("Going to sleep now");                   // Mise en veille profonde
    tft.fillScreen(TFT_BLACK);
    esp_deep_sleep_start();
  }
}


void LireSerial() {
  int inbyte;
  while (Serial.available() > 0) {
    inbyte = Serial.read();
    String sw;
    String valeur = "";
    int p;

    if (inbyte == 13) {
      SerialIn.trim();
      Serial.println(SerialIn);
      p = SerialIn.indexOf(":");
      if (p > 0) {
        sw = SerialIn.substring(0, p);
        valeur = SerialIn.substring(p + 1);
        sw.trim();
        valeur.trim();
      } else {
        sw = SerialIn;
      }

      if (sw.indexOf("restart") >= 0) {
        ESP.restart();
      }
      if (sw.indexOf("ssid") >= 0) {
        ssid = valeur;
        EcritureEnROM();
      }
      if (sw.indexOf("password") >= 0) {
        password = valeur;
        EcritureEnROM();
      }


      SerialIn = "";
    } else {
      SerialIn += String(char(inbyte));
    }
  }
}