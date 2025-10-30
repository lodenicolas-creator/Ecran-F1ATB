//************************************************
// Page principale HTML et Javascript 
//************************************************
const char *MainHtml = R"====(
 <!doctype html>
  <html><head><meta charset="UTF-8">
  <link rel="stylesheet" href="commun.css">
  <style>
    .ri { text-align: right;}
    .ce { text-align: center;}
    .ligne0 {display: none;background-color:#333;color:white;}
    .ligne1 {display: none;background-color:#666;color:white;}
    #result{text-align:center;display:table;margin:auto;}
    .col{display: table-cell;padding: 3px;text-align:left;}
    .colr{display: table-cell;padding: 3px;text-align:right;}
    .onglets{margin-top:4px;font-size:130%;}
    .Baccueil{border:inset 8px azure;}
    .w100{width:100%;position:absolute;top:4px;left:4px;}
    .centrer{text-align:center;}
  </style>
  <script src="/CommunJS"></script>
  </head>
  <body onload='init();' >
    <div class='onglets'><div class=' Boutons Baccueil'><a href='/'>Accueil</a></div><div class='Boutons'><a href='/Para'>Param&egrave;tres</a></div></div>
    <h2 id='nom_R'>Affichage Routeur Solaire - DISP</h2>
    <div id='result'><h4>Ouvrir la page "Paramètres"</h4></div>
    
    <br><br>
    <div class='pied'><div></div><div><a href='https:F1ATB.fr' >F1ATB.fr</a></div></div>
    <script >
      var titre=["Heure","Source", "Code Tarif", "Status","Temperature <small>Canaux 0 à 3</small>","Puissance apparente valide","Puissance Active Soutirée","Puissance Active Injectée",
        "Puissance Apparente Soutirée","Puissance Apparente Injectée","Energie du jour Soutirée","Energie du jour Injectée",
        "Energie Soutirée","Energie Injectée","Puissance Active (2) Soutirée","Puissance Active (2) Injectée",
        "Puissance Apparente (2) Soutirée","Puissance Apparente (2) Injectée","Energie (2) du jour Soutirée","Energie (2) du jour Injectée",
        "Energie (2) Soutirée","Energie (2) Injectée"];
      var unite=["","", "", "","°C","","W","W",
        "VA","VA","Wh","Wh",
        "Wh","Wh","W","W",
        "VA","VA","Wh","Wh",
        "Wh","Wh"];
      function init(){
        var S="";
        var L=titre.length;
        for (var i=0;i<L;i++){
            var j=i%2;
            S +="<div class='ligne" +j+"' id='L"+i+"'><div class='col'>"+titre[i]+"</div><div  class='colr' id='data" + i +"' ></div><div  class='col'>"+unite[i]+"</div></div>";
        }
        GH("result",S);
        LoadCouleur();
        LoadData();
      }
      function LoadData() {
          var xhttp = new XMLHttpRequest();
          xhttp.onreadystatechange = function() { 
            if (this.readyState == 4 && this.status == 200) {
                var DuRMS=this.responseText;
                var data_=DuRMS.split(RS);
                var S="";
                var L=data_.length-1;
                for (var i=0;i<L;i++){
                  GH("data"+i,data_[i]);
                  GID("L"+i).style.display ="table-row";
                }
                setTimeout('LoadData();',2000);
            }
            
          };
          xhttp.open('GET', 'ajax_data', true);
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
        setColorQuery('.ligne0',Cweb_TexteR);
        setColorQuery('.ligne1',Cweb_TexteR);
        setBgColorQuery('.Boutons',Cweb_FondB);
        setBgColorQuery('.Boutons2',Cweb_FondB);
        setBoColorQuery('table',Cweb_BordB);
        setBoColorQuery('.Boutons',Cweb_BordB);
        setBoColorQuery('.Boutons2',Cweb_BordB);
        setBgColorQuery('.ligne0',Cweb_FondR1);
        setBgColorQuery('.ligne1',Cweb_FondR2);
      }
    </script>
    <br></body></html>
)====";

