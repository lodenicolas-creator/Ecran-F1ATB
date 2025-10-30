//Sorties Afficheur
void InitGraph() {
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
  C16disp_FondCourant = C16disp_Fond;
  Serial.println("C16disp_W5000 " + ULtoHex(C16disp_W5000)+ULtoHex(Cdisp_W5000));
  Serial.println("C16disp_W_500 " + ULtoHex(C16disp_W_500)+ULtoHex(Cdisp_W_500));
  Serial.println("C16disp_W___0 " + ULtoHex(C16disp_W___0)+ULtoHex(Cdisp_W___0));
  Serial.println("C16disp_w_500 " + ULtoHex(C16disp_w_500)+ULtoHex(Cdisp_w_500));
  Serial.println("C16disp_w5000 " + ULtoHex(C16disp_w5000)+ULtoHex(Cdisp_w5000));
  tft.init();
  RempliFond();
  tft.setRotation(1);
  tft.setTextColor(C16disp_Texte, C16disp_FondCourant);
  tft.println("Booting");
  tft.setFreeFont(FS12);
  tft.setTextDatum(MC_DATUM);
  tft.drawString("Affichage Routeur", 120, 50, GFXFF);
  tft.drawString("F1ATB", 120, 90, GFXFF);
}
void Affichage() {
  tft.setTextColor(C16disp_Texte, C16disp_FondCourant);
  if (WiFi.getMode() != WIFI_STA) {
    EcranInit1();
  } else {
    switch (idxDisp) {
      case 0:
        TraceWatt();  //Page principale
        break;
      case 1:
        Trace_Valeurs();
        break;
      case 2:
        TraceCourbe();
        break;
      case 3:
        TraceInfo();
        break;
    }
  }
}

void TraceWatt() {
  int H;
  int WX;
  int Wmax=240;
  RempliFond();
  tft.setTextColor(C16disp_Texte, C16disp_FondCourant);
  TraceTarif();
  //Heure
  
  tft.setFreeFont(FS9);
  tft.setTextDatum(TL_DATUM);
  tft.drawString(Heure, 3, 3, 1);
  //Température
  if (Temperature > -100 && refTemp >= 0) {
    char V[10];
    sprintf(V, "%3.1f C", Temperature);
    String Tem = String(V);
    tft.setTextDatum(TR_DATUM);
    tft.drawString(Tem, 187, 3, 1);
  }

  //Ouverture
  if (HouvertureAct >= 0) {
    int Hmax = 134;
    if (LTARF != "") Hmax = 115;
    Wmax=193;
    if (choixAffi < 3) {
      H = 1 + int(float(HouvertureAct * Hmax) / 100.0);
      tft.drawFastVLine(194, 0, 135, C16disp_Ligne);
      tft.fillRectVGradient(195, 135 - H, 45, H, C16disp_Ouvre, C16disp_FondCourant);
    } else {
      H = 2 + int(float(HouvertureAct * 40) / 100.0);
      int R = 2 + int(float(HouvertureAct * 22) / 100.0);
      tft.fillRoundRect(217 - R, 62 - H, 2 * R, 2 * H, R, C16disp_Ouvre);
    }
    tft.setTextDatum(TR_DATUM);
    tft.setTextColor(C16disp_Texte, C16disp_FondCourant);
    tft.drawString(OuvertureAct, 237, 100, 1);
    tft.drawString(Hequiv, 237, 120, 1);
  }

  //Watt en chiffre
  int Wmax2=Wmax/2;
  tft.setFreeFont(FSB24);
  tft.setTextDatum(MC_DATUM);
  int Y = 54;
  if (choixAffi == 2) Y = 67;
  tft.drawString(String(LastW) + " W", Wmax2, Y, GFXFF);

  //Watt graphique couleur
  tft.setTextDatum(TL_DATUM);
  switch (choixAffi) {
    case 0:  //Barre Bichrome
      tft.drawFastHLine(0, 97, Wmax, C16disp_Ligne);
      if (LastW > 0) {
        WX = floor(LastW * Wmax / 6000);  //Max conso 12kW
        WX = min(WX, Wmax);
        tft.fillRect(0, 98, WX, 37, C16disp_W5000);
      } else {
        WX = floor(LastW * Wmax / 3000);  // Pas la meme échelle pour production Max 2kW
        WX = max(WX, -Wmax);
        tft.fillRect(Wmax + WX, 98, -WX, 37, C16disp_w5000);
      }
      break;
    case 1:
      tft.fillRect(0, 98, Wmax, 37, WattToColor());
      break;

    case 3:
      int WX = 2 + floor(abs(LastW) * Wmax2 / 2000);
      WX = min(WX, Wmax2-1);
      int R = 2 + int(WX / 6);
      tft.fillRoundRect(Wmax2 - WX, 116 - R, 2 * WX, 2 * R, R, WattToColor());
      break;
    
  }
}
void Trace_Valeurs() {
  tft.setFreeFont(FS9);
  RempliFond();
  TraceTarif();
  tft.setTextColor(C16disp_Texte, C16disp_FondCourant);
  tft.drawString("Puissance Active : " + String(LastW) + " W", 8, 30, 1);
  tft.drawString("Soutire  : " + String(PVAS_M) + " VA", 8, 50, 1);  //Prend pas les accents
  tft.drawString("Injecte : " + String(PVAI_M) + " VA", 8, 70, 1);
  tft.drawString("Soutire ce jour : " + String(EnergieJour_M_Soutiree) + " Wh", 8, 90, 1);
  tft.drawString("Injecte ce jour : " + String(EnergieJour_M_Injectee) + " Wh", 8, 110, 1);
}

void TraceCourbe() {
  RempliFond();
  TraceTarif();
  int Pmin = -10;
  int Pmax = 10;
  int i;
  int heure;
  for (i = 0; i < 240; i++) {
    Pmin = min(Pmin, tabPw[i]);
    Pmax = max(Pmax, tabPw[i]);
  }
  Pmax = 1.05 * max(Pmax, -Pmin);
  Pmin = -Pmax;
  int idx = (idxPw + 1) % 240;
  ;
  int X0 = 0;
  int Y0 = map(tabPw[idx], Pmin, Pmax, 135, 0);
  for (i = 1; i < 240; i++) {
    int X1 = i;
    idx = (idx + 1) % 240;
    int Y1 = map(tabPw[idx], Pmin, Pmax, 135, 0);
    tft.drawLine(X0, Y0, X1, Y1, C16disp_Graph);
    X0 = X1;
    Y0 = Y1;
  }

  tft.setFreeFont(FS9);
  tft.setTextColor(C16disp_Texte, C16disp_FondCourant);
  tft.drawString("W", 8, 3, 1);
  tft.setTextColor(C16disp_Texte, C16disp_FondCourant);
  int X1;
  for (i = 0; i <= 4; i++) {
    heure = -i * 8;
    X0 = 240 - i * 48;
    X1 = X0 - 10;
    tft.drawString(String(heure) + "h", X1, 80, 1);
    tft.drawLine(X0, 67, X0, 70, C16disp_Texte);
  }
}
void TraceInfo() {
  tft.setFreeFont(FS9);
  tft.setTextColor(C16disp_Texte, C16disp_FondCourant);
  RempliFond();
  TraceTarif();
  tft.drawString("IP ESP32 cet affichage : ", 8, 10, 1);
  tft.drawString("  - " + WiFi.localIP().toString(), 8, 30, 1);
  tft.drawString("IP source externe  : ", 8, 55, 1);
  tft.drawString("  - " + IPext + ":" + PortExt, 8, 75, 1);
  String S = "Niveau WIFI        : " + String(WiFi.RSSI()) + " dBm";
  tft.drawString(S, 8, 100, 1);
  S = "Version : " + String(Version);
  tft.drawString(S, 8, 120, 1);
}
void TraceTarif() {
  String Tarif[5] = { "PLEINE", "CREUSE", "BLEU", "BLANC", "ROUGE" };
  unsigned int couleur[5] = { TFT_RED, TFT_GREEN, TFT_BLUE, TFT_WHITE, TFT_RED };
  int i;
  if (LTARF != "") {
    tft.drawRect(194, 1, 46, 18, C16disp_Ligne);
    for (i = 0; i < 5; i++) {
      if (LTARF.indexOf(Tarif[i]) >= 0) {
        tft.fillRect(195, 2, 45, 16, couleur[i]);
      }
    }
  }

  long lendemain = int(strtol(STGE.c_str(), NULL, 16)) / 4;
  if (lendemain > 0) {
    tft.drawRect(226, 1, 14, 18, C16disp_Ligne);
    tft.fillRect(227, 2, 13, 16, couleur[lendemain + 1]);
  }
}
void EcranInit1() {
  tft.setFreeFont(FS9);
  tft.setTextColor(C16disp_Texte, C16disp_FondCourant);
  RempliFond();
  TraceTarif();
  tft.drawString("Initialisation", 60, 10, 1);
  tft.drawString("Connectez vous au WIFI : ,", 8, 35, 1);
  tft.drawString("DISP-ESP32...", 60, 55, 1);
  tft.drawString("Dans un navigateur Web,", 8, 75, 1);
  tft.drawString("rentrez l'adresse IP :", 8, 95, 1);
  tft.drawString("192.168.4.1,", 60, 115, 1);
}
void RempliFond() {
  switch (choixAffi) {
    case 2:
      C16disp_FondCourant = WattToColor();
      break;
    default:
    C16disp_FondCourant = C16disp_Fond;
      break;
  }
  tft.fillScreen(C16disp_FondCourant);
}
int WattToColor() {
  int couleur = 0;
  Serial.println();
  Serial.println("LastW : " +String(LastW));
  if (LastW >= 5000) {
    couleur = C16disp_W5000;
  } else if (LastW < 5000 && LastW >= 500) {
    couleur = calculCouleur(500, 5000, C16disp_W_500, C16disp_W5000);
  } else if (LastW < 500 && LastW >= 0) {
    couleur = calculCouleur(0, 500, C16disp_W___0, C16disp_W_500);
  } else if (LastW < 0 && LastW >= -500) {
    couleur = calculCouleur(-500, 0, C16disp_w_500, C16disp_W___0);
  } else if (LastW < -500 && LastW > -5000) {
    couleur = calculCouleur(-5000, -500, C16disp_w5000, C16disp_w_500);
  } else if (LastW <= -5000) {
    couleur = C16disp_w5000;
  }
  return couleur;
}
int calculCouleur(int S1, int S2, int C1, int C2) {  //Couleur interpollé / Watt
  float K = float(LastW - S1) / float(S2 - S1);
  int red1 = (C1 >> 11) & 0x001F;
  int red2 = (C2 >> 11) & 0x001F;
  int red = red1 + int(float(red2 - red1) * K);
  red = red & 0x001F;
  red = (red << 11);
  int green1 = (C1 >> 5) & 0x003F;
  int green2 = (C2 >> 5) & 0x003F;
  int green = green1 + int(float(green2 - green1) * K);
  green = green & 0x003F;
  green = (green << 5);
  int blue1 = C1 & 0x001F;
  int blue2 = C2 & 0x001F;
  int blue = blue1 + int(float(blue2 - blue1) * K);
  blue = blue & 0x001F;
  return red + green + blue;
}