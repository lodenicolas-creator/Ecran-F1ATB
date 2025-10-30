// ***************
// *  WEB SERVER *
// ***************
void Init_Server() {
  //Init Web Server on port 80
  server.on("/", handleRoot);
  server.on("/ajax_data", handle_ajax_data);
  server.on("/Para", handlePara);
  server.on("/ParaAjax", handleParaAjax);
  server.on("/Couleurs", handleCouleurs);
  server.on("/CouleurAjax", handleCouleurAjax);
  server.on("/ParaUpdate", handleParaUpdate);
  server.on("/CouleursUpdate", handleCouleursUpdate);
  server.on("/OTA", handleOTA);
  server.on("/restart", handleRestart);
  server.on("/AP_ScanWifi", handleAP_ScanWifi);
  server.on("/AP_SetWifi", handleAP_SetWifi);
  server.on("/commun.css", handleCommunCSS);
  server.on("/CommunJS", handleCommunJS);
  server.onNotFound(handleNotFound);
  /*handling uploading firmware file */
  server.on(
    "/update", HTTP_POST, []() {
      server.sendHeader("Connection", "close");
      server.send(200, "text/plain", (Update.hasError()) ? "FAIL" : "OK");
      ESP.restart();
    },
    []() {
      HTTPUpload& upload = server.upload();
      if (upload.status == UPLOAD_FILE_START) {
        Serial.printf("Update: %s\n", upload.filename.c_str());
        if (!Update.begin(UPDATE_SIZE_UNKNOWN)) {  //start with max available size
          Update.printError(Serial);
        }
      } else if (upload.status == UPLOAD_FILE_WRITE) {
        /* flashing firmware to ESP*/
        if (Update.write(upload.buf, upload.currentSize) != upload.currentSize) {
          Update.printError(Serial);
        }
      } else if (upload.status == UPLOAD_FILE_END) {
        if (Update.end(true)) {  //true to set the size to the current progress
          Serial.printf("Update Success: %u\nRebooting...\n", upload.totalSize);
        } else {
          Update.printError(Serial);
        }
      }
    });

  
  server.begin();
  Serial.println("HTTP server started");
}


void handleRoot() {  //Pages principales
  server.sendHeader("Connection", "close");
  if (WiFi.getMode() != WIFI_STA) {  // en AP et STA mode
    server.send(200, "text/html", String(ConnectAP_Html));
  } else {  //Station Mode seul
    if (RMS_Nom == "") Lecture_Noms();
    server.sendHeader("Connection", "close");
    server.send(200, "text/html", String(MainHtml));
  }
  previousIRMillis = millis();
  dureeAllumageMillis = 200000;
}
void handle_ajax_data() {
  String S = "";
  for (int i = 0; i < Imax; i++) {
    S += data_[i] + RS;
  }
  server.sendHeader("Connection", "close");
  server.send(200, "text/html", S);
  previousIRMillis = millis();
  dureeAllumageMillis = 20000;
}
void handlePara() {
  if (RMS_Nom == "") Lecture_Noms();
  server.sendHeader("Connection", "close");
  server.send(200, "text/html", String(ParaHtml));
  previousIRMillis = millis();
  dureeAllumageMillis = 200000;
}
void handleParaAjax() {
  String S = String(RMSextIP) + RS + String(PortExt) + RS + String(hostname) + RS + String(Version) + GS;
  int T = int(millis() / 36000);
  float H = float(T) / 100;
  S += String(H) + RS + WiFi.RSSI() + RS + WiFi.BSSIDstr() + RS + WiFi.macAddress() + RS + ssid + RS + WiFi.localIP().toString() + RS + WiFi.gatewayIP().toString() + RS + WiFi.subnetMask().toString();
  S += GS + RMS_Nom + GS + String(refTemp) + RS + String(selAct) + RS + String(choixAffi);
  server.sendHeader("Connection", "close");
  server.send(200, "text/html", String(S));
  previousIRMillis = millis();
  dureeAllumageMillis = 200000;
}
void handleCouleurs() {
  if (RMS_Nom == "") Lecture_Noms();
  server.sendHeader("Connection", "close");
  server.send(200, "text/html", String(CouleursHtml));
  previousIRMillis = millis();
  dureeAllumageMillis = 200000;
}
void handleCouleurAjax() {
  //Couleurs Web
  String S = ULtoHex(Cweb_FondH) + RS + ULtoHex(Cweb_FondM) + RS + ULtoHex(Cweb_Texte) + RS;
  S += ULtoHex(Cweb_FondS) + RS + ULtoHex(Cweb_TexteS) + RS;                               //Saisie
  S += ULtoHex(Cweb_FondB) + RS + ULtoHex(Cweb_BordB) + RS;                                //Boutons
  S += ULtoHex(Cweb_FondR1) + RS + ULtoHex(Cweb_FondR2) + RS + ULtoHex(Cweb_TexteR) + GS;  //Rapport
  //Couleurs Display
  S += ULtoHex(Cdisp_Fond) + RS + ULtoHex(Cdisp_Texte) + RS;
  S += ULtoHex(Cdisp_Ligne) + RS + ULtoHex(Cdisp_Graph) + RS + ULtoHex(Cdisp_Ouvre) + RS;
  S += ULtoHex(Cdisp_W5000) + RS + ULtoHex(Cdisp_W_500) + RS + ULtoHex(Cdisp_W___0) + RS + ULtoHex(Cdisp_w_500) + RS + ULtoHex(Cdisp_w5000);

  server.sendHeader("Connection", "close");
  server.send(200, "text/html", String(S));
  previousIRMillis = millis();
  dureeAllumageMillis = 200000;
}
void handleParaUpdate() {
  unsigned long OldIp = RMSextIP;
  String lesparas = server.arg("lesparas") + RS;
  RMSextIP = strtoul(StrExtrait(lesparas, 0, RS).c_str(), NULL, 10);
  if (RMSextIP != OldIp) RMS_Nom = "";
  PortExt = StrExtrait(lesparas, 1, RS).toInt();
  refTemp = StrExtrait(lesparas, 2, RS).toInt();
  selAct = StrExtrait(lesparas, 3, RS).toInt();
  choixAffi = StrExtrait(lesparas, 4, RS).toInt();

  EcritureEnROM();
  for (int i = 0; i < Taille_data; i++) {
    data_[i] = "";
  }
  server.sendHeader("Connection", "close");
  server.send(200, "text/plain", "OK");
  previousIRMillis = millis();
  dureeAllumageMillis = 200000;
  Lecture_Noms();
}
void handleCouleursUpdate() {
  String lesparas = server.arg("lesparas") + RS;
  String Cweb = StrExtrait(lesparas, 0, GS);
  Cweb_FondH = ConvCouleur(StrExtrait(Cweb, 0, RS));
  Cweb_FondM = ConvCouleur(StrExtrait(Cweb, 1, RS));
  Cweb_Texte = ConvCouleur(StrExtrait(Cweb, 2, RS));
  Cweb_FondS = ConvCouleur(StrExtrait(Cweb, 3, RS));
  Cweb_TexteS = ConvCouleur(StrExtrait(Cweb, 4, RS));
  Cweb_FondB = ConvCouleur(StrExtrait(Cweb, 5, RS));
  Cweb_BordB = ConvCouleur(StrExtrait(Cweb, 6, RS));
  Cweb_FondR1 = ConvCouleur(StrExtrait(Cweb, 7, RS));
  Cweb_FondR2 = ConvCouleur(StrExtrait(Cweb, 8, RS));
  Cweb_TexteR = ConvCouleur(StrExtrait(Cweb, 9, RS));
  String Cdisp = StrExtrait(lesparas, 1, GS);
  Cdisp_Fond = ConvCouleur(StrExtrait(Cdisp, 0, RS));
  Cdisp_Texte = ConvCouleur(StrExtrait(Cdisp, 1, RS));
  Cdisp_Ligne = ConvCouleur(StrExtrait(Cdisp, 2, RS));
  Cdisp_Graph = ConvCouleur(StrExtrait(Cdisp, 3, RS));
  Cdisp_Ouvre = ConvCouleur(StrExtrait(Cdisp, 4, RS));
  Cdisp_W5000 = ConvCouleur(StrExtrait(Cdisp, 5, RS));
  Cdisp_W_500 = ConvCouleur(StrExtrait(Cdisp, 6, RS));
  Cdisp_W___0 = ConvCouleur(StrExtrait(Cdisp, 7, RS));
  Cdisp_w_500 = ConvCouleur(StrExtrait(Cdisp, 8, RS));
  Cdisp_w5000 = ConvCouleur(StrExtrait(Cdisp, 9, RS));

  C16disp_Fond = C24toC16(Cdisp_Fond);
  C16disp_Texte = C24toC16(Cdisp_Texte);
  C16disp_Ligne = C24toC16(Cdisp_Ligne);
  C16disp_Graph = C24toC16(Cdisp_Graph);
  C16disp_Ouvre = C24toC16(Cdisp_Ouvre);
  C16disp_W5000 = C24toC16(Cdisp_W5000);
  C16disp_W_500 = C24toC16(Cdisp_W_500);
  C16disp_W___0 = C24toC16(Cdisp_W___0);
  C16disp_w_500 = C24toC16(Cdisp_w_500);
  C16disp_w5000 = C24toC16(Cdisp_w5000);

  EcritureEnROM();
  for (int i = 0; i < Taille_data; i++) {
    data_[i] = "";
  }
  server.sendHeader("Connection", "close");
  server.send(200, "text/plain", "OK");
  previousIRMillis = millis();
  dureeAllumageMillis = 200000;
}
void handleOTA() {
  server.sendHeader("Connection", "close");
  server.send(200, "text/html", String(OtaHtml));
  previousIRMillis = millis();
  dureeAllumageMillis = 200000;
}

void handleAP_ScanWifi() {
  Bug_Host = 0;
  Serial.println("Scan start");

  // WiFi.scanNetworks will return the number of networks found.
  int n = WiFi.scanNetworks();
  Serial.println("Scan done");
  String S = "";
  if (n == 0) {
    Serial.println("Pas de réseau Wifi trouvé");
  } else {
    Serial.print(n);
    Serial.println(" réseaux trouvés");
    Serial.println("Nr | SSID                             | RSSI | CH | Encryption");
    for (int i = 0; i < n; ++i) {
      // Print SSID and RSSI for each network found
      Serial.printf("%2d", i + 1);
      Serial.print(" | ");
      Serial.printf("%-32.32s", WiFi.SSID(i).c_str());
      Serial.print(" | ");
      Serial.printf("%4d", WiFi.RSSI(i));
      Serial.println();
      S += WiFi.SSID(i).c_str() + RS + WiFi.RSSI(i) + GS;
    }
  }
  WiFi.scanDelete();
  server.sendHeader("Connection", "close");
  server.send(200, "text/html", S);
  previousIRMillis = millis();
  dureeAllumageMillis = 300000;
}
void handleAP_SetWifi() {
  Bug_Host = 0;
  Serial.println("Set Wifi");
  String NewSsid = server.arg("ssid");
  NewSsid.trim();
  String NewPassword = server.arg("passe");
  NewPassword.trim();
  Serial.println(NewSsid);
  Serial.println(NewPassword);
  ssid = NewSsid;
  password = NewPassword;
  Serial.println("Wifi Begin : " + ssid);
  WiFi.begin(ssid.c_str(), password.c_str());
  unsigned long newstartMillis = millis();
  while (WiFi.status() != WL_CONNECTED && (millis() - newstartMillis < 15000)) {  // Attente connexion au Wifi
    Serial.write('.');
    Serial.print(WiFi.status());
    delay(300);
  }
  String S = "";
  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    String IP = WiFi.localIP().toString();
    S = "Ok" + RS;
    S += "ESP 32 connecté avec succès au wifi : " + ssid + " avec l'adresse IP : " + IP;
    S += "<br><br> Connectez vous au wifi : " + ssid;
    S += "<br><br> Cliquez sur l'adresse : <a href='http://" + IP + "' >http://" + IP + "</a>";
    EcritureEnROM();
  } else {
    S = "No" + RS + "ESP32 non connecté à :" + ssid + "<br>";
  }
  server.sendHeader("Connection", "close");
  server.send(200, "text/html", S);
  delay(1000);
  ESP.restart();
  previousIRMillis = millis();
  dureeAllumageMillis = 200000;
}
void handleCommunCSS() {
  server.sendHeader("Connection", "close");
  server.send(200, "text/css", CommunCSS);
}
void handleCommunJS() {  //Code Javascript
  server.sendHeader("Connection", "close");
  server.send(200, "text/javascript", CommunJS);  // Javascript code
}

void handleNotFound() {  //Page Web pas trouvé
  String message = "Fichier non trouvé\n\n";
  message += "URI: ";
  message += server.uri();
  message += "\nMethod: ";
  message += (server.method() == HTTP_GET) ? "GET" : "POST";
  message += "\nArguments: ";
  message += server.args();
  message += "\n";
  for (uint8_t i = 0; i < server.args(); i++) {
    message += " " + server.argName(i) + ": " + server.arg(i) + "\n";
  }
  server.sendHeader("Connection", "close");
  server.send(404, "text/plain", message);
}
void handleRestart() {  // Eventuellement Reseter l'ESP32 à distance
  server.sendHeader("Connection", "close");
  server.send(200, "text/plain", "OK Reset. Attendez.");
  delay(1000);
  ESP.restart();
}

String StrExtrait(String S, int rang, String separ) {
  String R = "";
  int p = 0;
  while (rang >= 0) {
    S.trim();
    p = S.indexOf(separ);
    if (p > -1) {
      R = S.substring(0, p);
      S = S.substring(p + 1);
    } else {
      R = S;
    }
    rang--;
  }
  return R;
}