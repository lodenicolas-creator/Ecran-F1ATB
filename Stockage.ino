// ***************************
// Stockage des données en ROM
// ***************************
//Plan stockage
#define EEPROM_SIZE 512

void INIT_EEPROM(void) {
  if (!EEPROM.begin(EEPROM_SIZE)) {
    Serial.println("Failed to initialise EEPROM");
    Serial.println("Restarting...");
    delay(10000);
    ESP.restart();
  }
}

unsigned long LectureCle() {
  return EEPROM.readULong(0);
}

void LectureEnROM() {
  ssid = EEPROM.readString(10);
  password = EEPROM.readString(110);
  RMSextIP = EEPROM.readULong(200);
  PortExt = EEPROM.readUShort(204);
  refTemp = EEPROM.readShort(206);
  selAct = EEPROM.readShort(208);
  choixAffi = EEPROM.readShort(210);

  Cdisp_Fond = EEPROM.readULong(220);
  Cdisp_Texte = EEPROM.readULong(224);
  Cdisp_Ligne = EEPROM.readULong(228);
  Cdisp_Graph = EEPROM.readULong(232);
  Cdisp_Ouvre = EEPROM.readULong(236);
  Cdisp_W5000 = EEPROM.readULong(240);
  Cdisp_W_500 = EEPROM.readULong(244);
  Cdisp_W___0 = EEPROM.readULong(248);
  Cdisp_w_500 = EEPROM.readULong(252);
  Cdisp_w5000 = EEPROM.readULong(256);

  Cweb_FondH = EEPROM.readULong(280);
  Cweb_FondM = EEPROM.readULong(284);
  Cweb_Texte = EEPROM.readULong(288);
  Cweb_FondS = EEPROM.readULong(292);
  Cweb_TexteS = EEPROM.readULong(298);
  Cweb_FondB = EEPROM.readULong(302);
  Cweb_BordB = EEPROM.readULong(306);
  Cweb_TexteR = EEPROM.readULong(310);
  Cweb_FondR1 = EEPROM.readULong(314);
  Cweb_FondR2 = EEPROM.readULong(320);
}
void EcritureEnROM() {
  EEPROM.writeULong(0, Cle_ROM);
  EEPROM.writeString(10, ssid);
  EEPROM.writeString(110, password);
  EEPROM.writeULong(200, RMSextIP);
  EEPROM.writeUShort(204, PortExt);
  EEPROM.writeShort(206,refTemp );
  EEPROM.writeShort(208,selAct );
  EEPROM.writeShort(210,choixAffi);

  EEPROM.writeULong(220, Cdisp_Fond);
  EEPROM.writeULong(224, Cdisp_Texte);
  EEPROM.writeULong(228, Cdisp_Ligne);
  EEPROM.writeULong(232, Cdisp_Graph);
  EEPROM.writeULong(236, Cdisp_Ouvre);
  EEPROM.writeULong(240, Cdisp_W5000);
  EEPROM.writeULong(244, Cdisp_W_500);
  EEPROM.writeULong(248, Cdisp_W___0);
  EEPROM.writeULong(252, Cdisp_w_500);
  EEPROM.writeULong(256, Cdisp_w5000);

  EEPROM.writeULong(280, Cweb_FondH);
  EEPROM.writeULong(284, Cweb_FondM);
  EEPROM.writeULong(288, Cweb_Texte);
  EEPROM.writeULong(292, Cweb_FondS);
  EEPROM.writeULong(298, Cweb_TexteS);
  EEPROM.writeULong(302, Cweb_FondB);
  EEPROM.writeULong(306, Cweb_BordB);
  EEPROM.writeULong(310, Cweb_TexteR);
  EEPROM.writeULong(314, Cweb_FondR1);
  EEPROM.writeULong(320,Cweb_FondR2);


  EEPROM.commit();
}
String ULtoHex(unsigned long x) {
  char buffer[15];
  ltoa(x, buffer, 16);
  String S = "000000" + String(buffer);
  int p = S.length();
  S = "#" + S.substring(p - 6);  //Format pour HTML color
  return S;
}
int C24toC16(unsigned long c) {  //Couleur 16 bits (5+6+5)
  unsigned long S;
  unsigned long X;
  S = (c >> 3) & 0x0000001F;
  X = (c >> 5) & 0x000007E0;
  S = S + X;
  X = (c >> 8) & 0x0000F800;
  S = S + X;
  return int(S);
}
unsigned long ConvCouleur(String V) {  //Notation CSS en UL
  V = V.substring(1);                  //enleve #
  return strtoul(V.c_str(), NULL, 16);
}
unsigned long CoulFonce(unsigned long c) {  //divise/2 les couleurs
  c = c & 0x00FEFEFE;
  c = (c >> 1);
  return c;
}