//***************************************************
// Page HTML et Javascript de gestion des Paramètres
//***************************************************
const char *ParaHtml = R"====(
  <!doctype html>
  <html><head><meta charset="UTF-8">
  <link rel="stylesheet" href="commun.css">
  <style> 
    .Zone{width:100%;border 1px solid grey;border-radius:10px;margin-top:10px;background-color:rgba(30,30,30,0.3);} 
    .form {margin:auto;padding:10px;display: table;text-align:left;width:100%;}
    .ligne {display: table-row;padding:10px;}
    .ligne2 {display: table-row;padding:0px;height:15px;}
    .boldT{text-align:left;font-weight:bold;padding:10px;}   
    label,input,select{display: table-cell;margin: 5px;text-align:left;font-size:20px;height:25px;}
    label{width:70%;}
    .Bparametres{border:inset 10px;}
    .Bgeneraux{border:inset 6px;}
    #BoutonsBas{display:block;text-align:right;margin-top:20px;}
    #DataESP32 { display:inline-block;margin:auto;padding:4px;color:black;background-color:rgba(200,200,200,0.3)}
    table {border:10px inset azure;}
    td { text-align: left;padding:4px;}
    .dispNone{display:none;}
  </style>
  <script src="/CommunJS"></script>
  </head>
  <body onLoad="LoadPara();LoadCouleur();">
    <div class='onglets'><div class='Boutons'><a href='/'>Accueil</a></div><div class='Bparametres Boutons'><a href='/Para'>Param&egrave;tres</a></div></div>
    <div class='onglets2'><div class='Boutons2 Bgeneraux'><a href='/Para'>Généraux</a></div><div class='Boutons2'><a href='/Couleurs'>Couleurs</a></div><div class='Boutons2'><a href='/OTA'>Mise à jour par OTA</a></div></div>
    <h2 id='nom_R'>Affichage Routeur Solaire - DISP</h2><h4>Param&egrave;tres</h4>
    <div class="Zone">
      <div class="boldT">Affichage routeur</div>
      <div class="form"  >
        <div class='ligne' id="ligneExt">
          <label for='RMSextIP'>Adresse IP ESP Routeur Source (ex : 192.168.1.248) : </label>
          <input type='text' name='RMSextIP' id='RMSextIP' value="0.0.0.0">
        </div>
        <div class='ligne' id="portExt">
          <label for='PortExt'>Port ESP Routeur externe (généralement 80) : </label>
          <input type='number' name='PortExt' id='PortExt' value=80 >
        </div>
        <div class='ligne' >
          <label for ='nomR'>Nom du routeur : </label>
          <input type='text' name='nomR' id='nomR' readonly >
        </div>
        <div class='ligne' >
          <label for='choixAffi' >Affichage Puissance :</label>
          <select  id='choixAffi' ><option value=0>Barre Horizontale Bichrome</option><option value=1>Barre Horizontale Multichrome</option>
          <option value=2>Fond Multichrome</option><option value=3>Bulle Multichrome</option></select>
        </div>
        <div class='ligne dispNone' id='selecTemp'>
          <label for='refTemp' >Affichage température :</label>
          <select  id='refTemp' ><option value=-1></option></select>
        </div>
        <div class='ligne dispNone' id='selecAct'>
          <label for='selAct' >Affichage ouverture :</label>
          <select  id='selAct' ><option value=-1></option></select>
        </div>
      </div>
    </div>
    <div  id='BoutonsBas'> 
        <div class="lds-dual-ring" id="attente"></div> 
        <input type='button' onclick="SendValues();" value='Sauvegarder' >
    </div>
    <br>
    <div id='DataESP32'></div>
    <div class='pied'><div></div><div id=adip_local></div></div>
    
    <div class='pied'><div>Afficheur Version : <span id='version'></span></div><div><a href='https:F1ATB.fr' >F1ATB.fr</a></div></div>
    <br>
    <script>
      
      function Init(){
        
      }
      function LoadPara() {
        var xhttp = new XMLHttpRequest();
            xhttp.onreadystatechange = function() { 
              if (this.readyState == 4 && this.status == 200) {
                var Retour=this.responseText;
                var LesParas=Retour.split(GS);
                var Para=LesParas[0].split(RS);
                var message=LesParas[1].split(RS);
                GID("RMSextIP").value=int2ip(Para[0]);
                GID("PortExt").value=Para[1];
                var ad_local="<a href='http://" + Para[2] + ".local'>http://" + Para[2] + ".local</a";
                GH("adip_local",ad_local);
                GH("version",Para[3]);
                var lesNoms = LesParas[2].split(US);
                GID('nomR').value=lesNoms[0];
                if (lesNoms[1] != ""){ //Les temperatures
                    LesTemp=lesNoms[1].split(FS);
                    var L=LesTemp.length-1;
                    var S="<option value=-1>Non affiché</option>";
                    for (var i=0;i<L;i++){
                        var T=LesTemp[i].split(ES);
                        S +="<option value=" + T[0] +">" + T[1] + "</option>";
                    }
                    GH('refTemp',S);
                    GID('selecTemp').style.display="table-row";
                }
                if (lesNoms[2] != ""){ //Les Actions
                    LesAct=lesNoms[2].split(FS);
                    var L=LesAct.length-1;
                    var S="<option value=-1>Non affiché</option>";
                    for (var i=0;i<L;i++){
                        var T=LesAct[i].split(ES);
                        S +="<option value=" + T[0] +">" + T[1] + "</option>";
                    }
                    GH('selAct',S);
                    GID('selecAct').style.display="table-row";
                }
                var lesIdx = LesParas[3].split(RS);
                GID('refTemp').value=lesIdx[0];
                GID('selAct').value=lesIdx[1];
                GID('choixAffi').value=lesIdx[2];

                var S='<table>';
                var H=parseInt(message[0]);
                H=H + (message[0]-H)*0.6;
                H=H.toFixed(2);
                H=H.replace(".", "h ")+"mn";
                S+='<tr><td>ESP On depuis :</td><td>'+H+'</td></tr>';
                S+='<tr><td>Niveau WiFi :</td><td>'+message[1]+' dBm</td></tr>';
                S+="<tr><td>Point d'acc&egrave;s WiFi :</td><td>"+message[2]+'</td></tr>';
                S+='<tr><td>Adresse MAC ESP32 :</td><td>'+message[3]+'</td></tr>';
                S+='<tr><td>R&eacute;seau WiFi :</td><td>'+message[4]+'</td></tr>';
                S+='<tr><td>Adresse IP ESP32 :</td><td>'+message[5]+'</td></tr>';
                S+='<tr><td>Adresse passerelle :</td><td>'+message[6]+'</td></tr>';
                S+='<tr><td>Masque du r&eacute;seau :</td><td>'+message[7]+'</td></tr>';
                S+='</table>';
                GH('DataESP32', S); 
              }         
            };
            xhttp.open('GET', 'ParaAjax', true);
            xhttp.send();
      }
      
      function SendValues(){
        GID("attente").style="visibility: visible;";
        var S= ip2int(GID("RMSextIP").value) + RS ;
        S += GID("PortExt").value + RS;
        S += GID("refTemp").value +RS + GID("selAct").value +RS + GID('choixAffi').value + RS;
        S="?lesparas="+clean(S);
        var xhttp = new XMLHttpRequest();
          xhttp.onreadystatechange = function() { 
            if (this.readyState == 4 && this.status == 200) {
              var retour=this.responseText;
              location.reload();
            }         
          };
          xhttp.open('GET', 'ParaUpdate'+S, true);
          xhttp.send();       
      }
      
      function setCouleur(){
        document.body.style.background='linear-gradient(' + Cweb_FondH +',' + Cweb_FondM +',' + Cweb_FondH +')';
        document.body.style.backgroundAttachment='fixed';
        document.body.style.color=Cweb_Texte;
        setColorQuery('h2',Cweb_Texte);
        setColorQuery('.pied',Cweb_Texte);
        setColorQuery('a:link',Cweb_Texte);
        setColorQuery('a:visited',Cweb_Texte);
        setColorQuery('a:hover',Cweb_Texte);
        setColorQuery('input',Cweb_TexteS);
        setColorQuery('#DataESP32',Cweb_TexteR);
        setBgColorQuery('.Boutons',Cweb_FondB);
        setBgColorQuery('.Boutons2',Cweb_FondB);
        setBgColorQuery('input',Cweb_FondS);
        setBgColorQuery('#DataESP32',Cweb_FondR1);
        setBgColorQuery('#nomR',Cweb_FondR1);
        setBoColorQuery('table',Cweb_BordB);
        setBoColorQuery('.Boutons',Cweb_BordB);
        setBoColorQuery('.Boutons2',Cweb_BordB);
      }
      
      
    </script>
  </body></html>
)====";

const char *CommunJS = R"====(
  var ES=String.fromCharCode(27); //Escape Separator
  var FS=String.fromCharCode(28); //File Separator
  var GS=String.fromCharCode(29); //Group Separator
  var RS=String.fromCharCode(30); //Record Separator
  var US=String.fromCharCode(31); //Unit Separator
  var Cdisp_Fond="#00007f";
  var Cdisp_Texte="#ffffff";
  var Cdisp_Ligne="#808080";
  var Cdisp_Graph="#ff0000";
  var Cdisp_Ouvre="#ffff00";
  var Cdisp_W5000="#ff0000";
  var Cdisp_W_500="#ff8000";
  var Cdisp_W___0="#ffffff";
  var Cdisp_w_500="#00ff80";
  var Cdisp_w5000="#00ff00";

  var Cweb_FondH="#000033"; //Haut
  var Cweb_FondM="#77b5fe"; //Milieu
  var Cweb_Texte="#ffffff";
  var Cweb_FondS="#ffffff"; //Saisie
  var Cweb_TexteS="#000000";
  var Cweb_FondB="#333333"; //Bouton
  var Cweb_BordB="#8888aa";
  var Cweb_TexteR="#000000"; //Rapport
  var Cweb_FondR1="#bbbbbb"; 
  var Cweb_FondR2="#dddddd"; 
  function LoadCouleur() {
    var xhttp = new XMLHttpRequest();
        xhttp.onreadystatechange = function() { 
          if (this.readyState == 4 && this.status == 200) {
            var Retour=this.responseText;
            var LesParas=Retour.split(GS);
            var Cweb=LesParas[0].split(RS);
            var Cdisp=LesParas[1].split(RS);
            Cweb_FondH=Cweb[0];
            Cweb_FondM=Cweb[1];
            Cweb_Texte=Cweb[2];
            Cweb_FondS=Cweb[3];
            Cweb_TexteS=Cweb[4];
            Cweb_FondB=Cweb[5];
            Cweb_BordB=Cweb[6];
            Cweb_FondR1=Cweb[7];
            Cweb_FondR2=Cweb[8];
            Cweb_TexteR=Cweb[9];
            Cdisp_Fond=Cdisp[0];
            Cdisp_Texte=Cdisp[1];
            Cdisp_Ligne=Cdisp[2];
            Cdisp_Graph=Cdisp[3];
            Cdisp_Ouvre=Cdisp[4];
            Cdisp_W5000=Cdisp[5];
            Cdisp_W_500=Cdisp[6];
            Cdisp_W___0=Cdisp[7];
            Cdisp_w_500=Cdisp[8];
            Cdisp_w5000=Cdisp[9];
            setCouleur();
          }         
        };
        xhttp.open('GET', 'CouleurAjax', true);
        xhttp.send();
  }
  function clean(S){ //Remplace & et ? pour les envois au serveur
    let res=S.replace(/\%/g,"%25");
    res = res.replace(/\&/g, "%26");
    res = res.replace(/\#/g, "%23");
    res = res.replace(/\+/g, "%2B");
    res=res.replace(/amp;/g,"");
    return res.replace(/\?/g,"%3F");
  }
  function GID(id) { return document.getElementById(id); };
  function GH(id, T) {
    if ( GID(id)){ GID(id).innerHTML = T; }
  }
  function setColorQuery(S,C){
    var liste=document.querySelectorAll(S);
    for (var i=0;i<liste.length;i++){
      liste[i].style.color=C;
    }
  }
  function setBgColorQuery(S,C){
    var liste=document.querySelectorAll(S);
    for (var i=0;i<liste.length;i++){
      liste[i].style.background=C;
    }
  }
  function setBoColorQuery(S,C){
    var liste=document.querySelectorAll(S);
    for (var i=0;i<liste.length;i++){
      liste[i].style.borderColor=C;
    }
  }
  function int2ip (V) {
    var ipInt=parseInt(V);
    return ( (ipInt>>>24) +'.' + (ipInt>>16 & 255) +'.' + (ipInt>>8 & 255) +'.' + (ipInt & 255) );
  }
  function ip2int(ip) {
    ip=ip.trim();
    return ip.split('.').reduce(function(ipInt, octet) { return (ipInt<<8) + parseInt(octet, 10)}, 0) >>> 0;
  }
)====";
const char *CommunCSS = R"====(
 * {box-sizing: border-box;}
    body {font-size:150%;text-align:center;width:100%;max-width:800px;margin:auto;background: linear-gradient(#003,#77b5fe,#003);background-attachment:fixed;color:white;}
    h2{text-align:center;color:white;}
    a:link {color:#eef;text-decoration: none;}
    a:visited {color:#eef;text-decoration: none;}
    .onglets{margin-top:4px;display:flex;justify-content:center;align-items: center;font-size:130%;}
    .onglets2{display:flex;justify-content:center;align-items: center;margin-top:10px;font-size:80%;}
    .Boutons{border:outset 4px grey;background-color:#333;border-radius:6px;padding-left:20px;padding-right:20px;margin-left:10px;margin-right:10px;}
    .Boutons2{border:outset 2px grey;background-color:#333;border-radius:4px;padding-left:20px;padding-right:20px;margin-left:10px;margin-right:10px;}
    .pied{display:flex;justify-content:space-between;font-size:14px;color:white;}
    .fsize10{font-size:10px;height:14px;}
    .fsize8{font-size:8px;}
    .lds-dual-ring {color: #cccc5b;visibility: hidden;}
    .lds-dual-ring,.lds-dual-ring:after {box-sizing: border-box;}
    .lds-dual-ring {display: inline-block;width: 80px;height: 80px;}
    .lds-dual-ring:after {content: " ";display: block;width: 64px;height: 64px;margin: 8px;border-radius: 50%;border: 6.4px solid currentColor;border-color: currentColor transparent currentColor transparent;animation: lds-dual-ring 1.2s linear infinite;}
    @keyframes lds-dual-ring {0% {transform: rotate(0deg);} 100% {transform: rotate(360deg);}}
)====";
