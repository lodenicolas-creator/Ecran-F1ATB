// Power Router client
//********************
//Recherche de la puissance auprès du routeur solaire de F1ATB
void Lecture_Puissance() {
  String url;
  int p;
  int min10new;
  String RMSExtDataB = "";
  String Gr[4];
  if(RMSextIP>0){
  // Use WiFiClient class to create TCP connections
  WiFiClient clientESP_RMS;
  byte arr[4];
  arr[0] = RMSextIP & 0xFF;          // 0x78
  arr[1] = (RMSextIP >> 8) & 0xFF;   // 0x56
  arr[2] = (RMSextIP >> 16) & 0xFF;  // 0x34
  arr[3] = (RMSextIP >> 24) & 0xFF;  // 0x12

  IPext = String(arr[3]) + "." + String(arr[2]) + "." + String(arr[1]) + "." + String(arr[0]);
  if (!clientESP_RMS.connect(IPext.c_str(), PortExt)) {
    Bug_Host++;
    Serial.println("Connexion vers " + String(IPext) + " échoué. Nb bug : " + String(Bug_Host));

    if (Bug_Host > 20) {
      ESP.restart();
    }
    clientESP_RMS.stop();
    delay(500);
    previousDataMillis = millis() + 4000;
    return;
  }
  // We now create a URI for the request
  url = "/ajax_data";

  clientESP_RMS.print(String("GET ") + url + " HTTP/1.1\r\n" + "Host: " + IPext + "\r\n" + "Connection: close\r\n\r\n");
  unsigned long timeout = millis();
  while (clientESP_RMS.available() == 0) {
    if (millis() - timeout > 5000) {
      Serial.println(">>> Client Timeout IPext : " + String(IPext));
      tft.println(">>> Client Timeout ! IPext : " + String(IPext));
      clientESP_RMS.stop();
      return;
    }
  }
  timeout = millis();
  // Lecture des données brutes distantes
  while (clientESP_RMS.available() && (millis() - timeout < 5000)) {
    RMSExtDataB += clientESP_RMS.readStringUntil('\r');
  }
  if (RMSExtDataB.length() > 300) {
    RMSExtDataB = "";
  }
  if (RMSExtDataB.indexOf("Deb") >= 0 && RMSExtDataB.indexOf("Fin") > 0) {  //Trame complète reçue
    RMSExtDataB = RMSExtDataB.substring(RMSExtDataB.indexOf("Deb") + 4);
    RMSExtDataB = RMSExtDataB.substring(0, RMSExtDataB.indexOf("Fin") + 3);
    String Sval = "";
    int idx = 0;
    while (RMSExtDataB.indexOf(GS) > 0) {
      Sval = RMSExtDataB.substring(0, RMSExtDataB.indexOf(GS));
      RMSExtDataB = RMSExtDataB.substring(RMSExtDataB.indexOf(GS) + 1);
      Gr[idx] = Sval;
      idx++;
    }
    Gr[idx] = RMSExtDataB;
    int Idx = 0;
    for (int i = 0; i < idx; i++) {
      while (Gr[i].indexOf(RS) >= 0) {
        Sval = Gr[i].substring(0, Gr[i].indexOf(RS));
        Gr[i] = Gr[i].substring(Gr[i].indexOf(RS) + 1);
        data_[Idx] = Sval;
        Idx++;
      }
      data_[Idx] = Gr[i];
      Idx++;
    }
    Imax = Idx;
    for (int i = 0; i < Idx; i++) {
      switch (i) {
        case 0:
          data_[i] ="  " +data_[i];
          Heure = data_[i].substring(data_[i].indexOf(':') - 2);
        case 1:
          Source_data = data_[i];
          break;
        case 2:
          LTARF = data_[i];
          break;
        case 3:
          STGE = data_[i];
          break;
        case 4:
          Temperature = StrExtrait(data_[i], refTemp, "|").toFloat();
          break;
        case 5:
          Pva_valide = data_[i].toInt();
          break;
        case 6:
          PuissanceS_M = data_[i].toInt();
          break;
        case 7:
          PuissanceI_M = data_[i].toInt();
          break;
        case 8:
          PVAS_M = data_[i].toInt();
          break;
        case 9:
          PVAI_M = data_[i].toInt();
          break;
        case 10:
          EnergieJour_M_Soutiree = data_[i].toInt();
          break;
        case 11:
          EnergieJour_M_Injectee = data_[i].toInt();
          break;
        case 12:
          Energie_M_Soutiree = data_[i].toInt();
          break;
        case 13:
          Energie_M_Injectee = data_[i].toInt();
          break;
        case 14:  //CAS UxIx2 avec une deuxieme sonde
          PuissanceS_T = data_[i].toInt();
          break;
        case 15:
          PuissanceI_T = data_[i].toInt();
          break;
        case 16:
          PVAS_T = data_[i].toInt();
          break;
        case 17:
          PVAI_T = data_[i].toInt();
          break;
        case 18:
          EnergieJour_T_Soutiree = data_[i].toInt();
          break;
        case 19:
          EnergieJour_T_Injectee = data_[i].toInt();
          break;
        case 20:
          Energie_T_Soutiree = data_[i].toInt();
          break;
        case 21:
          Energie_T_Injectee = data_[i].toInt();
          break;
      }
    }
    for (int i = Idx + 1; i < Taille_data; i++) {
      data_[i] = "";
    }
    esp_task_wdt_reset();
    delay(1);
    Bug_Host = 0;
    RMSExtDataB = "";
    clientESP_RMS.stop();
  }

  LastW = int(PuissanceS_M - PuissanceI_M);  //Watt value
  min10new = int(Heure.substring(3, 5).toInt() / 10);
  if (min10new != min10) {
    tabPw[idxPw] = LastW;
    min10 = min10new;
    idxPw = (1 + idxPw) % 240;
  }
  }
}

void Lecture_Noms() {
  String RMSExtDataB = "";
if(RMSextIP>0){
  // Use WiFiClient class to create TCP connections
  WiFiClient clientESP_RMS;
  byte arr[4];
  arr[0] = RMSextIP & 0xFF;          // 0x78
  arr[1] = (RMSextIP >> 8) & 0xFF;   // 0x56
  arr[2] = (RMSextIP >> 16) & 0xFF;  // 0x34
  arr[3] = (RMSextIP >> 24) & 0xFF;  // 0x12

  IPext = String(arr[3]) + "." + String(arr[2]) + "." + String(arr[1]) + "." + String(arr[0]);
  if (!clientESP_RMS.connect(IPext.c_str(), PortExt)) {
    Serial.println("Connexion vers  ESP_RMS (Noms) " + String(IPext) + " échoué. Nb bug : " + String(Bug_Host));

    Bug_Host++;
    if (Bug_Host > 20) {
      ESP.restart();
    }
    clientESP_RMS.stop();
    delay(500);
    previousDataMillis = millis() + 4000;
    return;
  }
  String url = "/ajax_Noms";
  clientESP_RMS.print(String("GET ") + url + " HTTP/1.1\r\n" + "Host: " + IPext + "\r\n" + "Connection: close\r\n\r\n");
  unsigned long timeout = millis();
  while (clientESP_RMS.available() == 0) {
    if (millis() - timeout > 5000) {
      Serial.println("client ESP_RMS (Noms) Timeout !" + IPext);
      clientESP_RMS.stop();
      return;
    }
  }
  timeout = millis();
  // Lecture des données brutes distantes
  while (clientESP_RMS.available() && (millis() - timeout < 5000)) {
    RMSExtDataB += clientESP_RMS.readStringUntil('\r');
  }
  if (RMSExtDataB.length() > 600) {
    RMSExtDataB = "";
  }
  int p = RMSExtDataB.indexOf(GS);
  RMSExtDataB = RMSExtDataB.substring(p + 1);
  if (RMSExtDataB.indexOf(US) > 0) {  //Trame semble OK
    RMS_Nom = RMSExtDataB;
  }
}
}
void LectureAction() {
  String RMSExtDataB = "";
  OuvertureAct = "****";
  Hequiv = "****";
  HouvertureAct=-1;
  if (selAct >= 0 && RMSextIP>0) {
    // Use WiFiClient class to create TCP connections
    WiFiClient clientESP_RMS;
    byte arr[4];
    arr[0] = RMSextIP & 0xFF;          // 0x78
    arr[1] = (RMSextIP >> 8) & 0xFF;   // 0x56
    arr[2] = (RMSextIP >> 16) & 0xFF;  // 0x34
    arr[3] = (RMSextIP >> 24) & 0xFF;  // 0x12

    IPext = String(arr[3]) + "." + String(arr[2]) + "." + String(arr[1]) + "." + String(arr[0]);
    if (!clientESP_RMS.connect(IPext.c_str(), PortExt)) {
      Bug_Host++;
      Serial.println("Connexion vers ESP_RMS (Action) " + String(IPext) + " échoué. Nb bug : " + String(Bug_Host));
      if (Bug_Host > 20) {
        ESP.restart();
      }
      clientESP_RMS.stop();
      delay(500);
      previousDataMillis = millis() + 4000;
      return;
    }
    String url = "/ajax_etatActionX?NumAction=" + String(selAct);
    clientESP_RMS.print(String("GET ") + url + " HTTP/1.1\r\n" + "Host: " + IPext + "\r\n" + "Connection: close\r\n\r\n");
    unsigned long timeout = millis();
    while (clientESP_RMS.available() == 0) {
      if (millis() - timeout > 5000) {
        Serial.println("client ESP_RMS (Action) Timeout !" + IPext);
        clientESP_RMS.stop();
        return;
      }
    }
    timeout = millis();
    // Lecture des données brutes distantes
    while (clientESP_RMS.available() && (millis() - timeout < 5000)) {
      RMSExtDataB += clientESP_RMS.readStringUntil('\r');
    }
    if (RMSExtDataB.length() > 600) {
      RMSExtDataB = "";
    }
    int p = RMSExtDataB.indexOf(GS);
    RMSExtDataB = RMSExtDataB.substring(p - 1);
    int Actif = StrExtrait(RMSExtDataB, 0, GS).toInt();
    if (Actif > 0) {
      OuvertureAct = StrExtrait(RMSExtDataB, 1, GS);
      HouvertureAct = OuvertureAct.toInt();
      OuvertureAct +="%";
      int Hdeci=StrExtrait(RMSExtDataB, 2, GS).toInt();
      int Heure=int(Hdeci/100);
      int min= int ((Hdeci- 100*Heure)*60);
      min = 100 + min/100;
      String M=String(min);
      Hequiv= String(Heure) + ":" + M.substring(1);
    }
  }
}
