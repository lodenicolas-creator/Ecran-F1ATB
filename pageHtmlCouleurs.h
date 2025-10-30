//***************************************************
// Page HTML et Javascript de gestion des Paramètres
//***************************************************
const char *CouleursHtml = R"====(
  <!doctype html>
  <html><head><meta charset="UTF-8">
  <link rel="stylesheet" href="commun.css">
  <style> 
    .Zone{width:100%;border 1px solid grey;border-radius:10px;margin-top:10px;background-color:rgba(30,30,30,0.3);} 
    .form {margin:auto;padding:10px;display: table;text-align:left;width:100%;}
    .ligne {display: table-row;padding:10px;}
    .ligne2 {display: table-row;padding:0px;height:15px;}
    .boldT{text-align:left;font-weight:bold;padding:10px;}   
    label,input{display: table-cell;margin: 5px;text-align:left;font-size:20px;height:25px;}
    label{width:70%;}
    .Bparametres{border:inset 10px;}
    .Bcouleurs{border:inset 6px;}
    #BoutonsBas{display:block;text-align:right;margin-top:20px;}
    table {border:10px inset azure;}
    td { text-align: left;padding:4px;}
  </style>
  <script src="/CommunJS"></script>
  </head>
  <body onLoad="LoadPara();LoadCouleur();">
    <div class='onglets'><div class='Boutons'><a href='/'>Accueil</a></div><div class='Bparametres Boutons'><a href='/Para'>Param&egrave;tres</a></div></div>
    <div class='onglets2'><div class='Boutons2'><a href='/Para'>Généraux</a></div><div class='Boutons2 Bcouleurs'><a href='/Couleurs'>Couleurs</a></div><div class='Boutons2'><a href='/OTA'>Mise à jour par OTA</a></div></div>
    <h2 id='nom_R'>Affichage Routeur Solaire - DISP</h2><h4>Couleurs</h4>
    <div class="Zone">
        <div class="boldT">Couleurs Afficheur</div>
        <div class="form"  >
          <div class='ligne'>
            <label for='Cdisp_Fond'>Fond : </label>
            <input type='color' id='Cdisp_Fond' name='Cdisp_Fond' value='#00007f' onchange='readCouleur();'>
          </div>
          <div class='ligne'>
            <label for='Cdisp_Texte'>Texte :</label>
            <input type='color' id='Cdisp_Texte' name='Cdisp_Texte' value='#ffffff'  onchange='readCouleur();'>
          </div>
          <div class='ligne'>
            <label for='Cdisp_Ligne'>Ligne :</label>
            <input type='color' id='Cdisp_Ligne' name='Cdisp_Ligne' value='#ffff00'  onchange='readCouleur();'>
          </div>
          <div class='ligne2'></div>
          <div class='ligne'>
            <label for='Cdisp_Graph'>Graphique :</label>
            <input type='color' id='Cdisp_Graph' name='Cdisp_Graph' value='#ff0000'  onchange='readCouleur();'>
          </div>
          <div class='ligne'>
            <label for='Cdisp_Ouvre'>Ouverture :</label>
            <input type='color' id='Cdisp_Ouvre' name='Cdisp_Ouvre' value='#ffffff'  onchange='readCouleur();'>
          </div>
          <div class='ligne2'></div>
          <div class='ligne'>
            <label for='Cdisp_W5000'>+ 5000 W :</label>
            <input type='color' id='Cdisp_W5000' name='Cdisp_W5000' value='#ff0000'  onchange='readCouleur();'>
          </div>
          <div class='ligne'>
            <label for='Cdisp_W_500'>+ 500 W :</label>
            <input type='color' id='Cdisp_W_500' name='Cdisp_W_500' value='#ff8000'  onchange='readCouleur();'>
          </div>
          <div class='ligne'>
            <label for='Cdisp_W___0'>0 W :</label>
            <input type='color' id='Cdisp_W___0' name='Cdisp_W___0' value='#ffffff'  onchange='readCouleur();'>
          </div>
          <div class='ligne'>
            <label for='Cdisp_w_500'>- 500 W :</label>
            <input type='color' id='Cdisp_w_500' name='Cdisp_w_500' value='#00ff80'  onchange='readCouleur();'>
          </div>
          <div class='ligne'>
            <label for='Cdisp_w5000'>- 5000 W :</label>
            <input type='color' id='Cdisp_w5000' name='Cdisp_w5000' value='#7000ff'  onchange='readCouleur();'>
          </div>        
        </div>
    </div>
    <div class="Zone">
        <div class="boldT">Couleurs pages web</div>
        <div class="form"  >
          <div class='ligne'>
            <label for='Cweb_FondH'>Fond-haut :</label>
            <input type='color' id='Cweb_FondH' name='Cweb_FondH' value='#00007f' onchange='readCouleur();'>
          </div>
          <div class='ligne'>
            <label for='Cweb_FondM'>Fond-milieu:</label>
            <input type='color' id='Cweb_FondM' name='Cweb_FondM' value='#77b5fe' onchange='readCouleur();'>
          </div>
          <div class='ligne'>
            <label for='Cweb_Texte'>Texte :</label>
            <input type='color' id='Cweb_Texte' name='Cweb_Texte' value='#ffffff'  onchange='readCouleur();'>
          </div>
          <div class='ligne2'></div>
          <div class='ligne'>
            <label for='Cweb_FondS'>Fond-saisie :</label>
            <input type='color' id='Cweb_FondS' name='Cweb_FondS' value='#ffffff'  onchange='readCouleur();'>
          </div>
          <div class='ligne'>
            <label for='Cweb_TexteS'>Texte-saisie :</label>
            <input type='color' id='Cweb_TexteS' name='Cweb_TexteS' value='#000000'  onchange='readCouleur();'>
          </div>
          <div class='ligne2'></div>
          <div class='ligne'>
            <label for='Cweb_FondB'>Fond-bouton :</label>
            <input type='color' id='Cweb_FondB' name='Cweb_FondB' value='#333333'  onchange='readCouleur();'>
          </div>
          <div class='ligne'>
            <label for='Cweb_BordB'>Bord-bouton :</label>
            <input type='color' id='Cweb_BordB' name='Cweb_BordB' value='#8888aa'  onchange='readCouleur();'>
          </div>
          <div class='ligne2'></div>
          <div class='ligne'>
            <label for='Cweb_FondR1'>Fond-rapport 1 :</label>
            <input type='color' id='Cweb_FondR1' name='Cweb_FondR1' value='#bbbbbb'  onchange='readCouleur();'>
          </div>
          <div class='ligne'>
            <label for='Cweb_FondR2'>Fond-rapport 2 :</label>
            <input type='color' id='Cweb_FondR2' name='Cweb_FondR2' value='#dddddd'  onchange='readCouleur();'>
          </div>
          <div class='ligne'>
            <label for='Cweb_TexteR'>Texte-rapport 1 :</label>
            <input type='color' id='Cweb_TexteR' name='Cweb_TexteR' value='#000000'  onchange='readCouleur();'>
          </div>
        </div>
    </div>
    <div  id='BoutonsBas'> 
        <div class="lds-dual-ring" id="attente"></div> 
        <input type='button' onclick="SendValues();" value='Sauvegarder' >
    </div>
    <br>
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
                var ad_local="<a href='http://" + Para[2] + ".local'>http://" + Para[2] + ".local</a";
                GH("adip_local",ad_local);
                GH("version",Para[3]); 
              }         
            };
            xhttp.open('GET', 'ParaAjax', true);
            xhttp.send();
      }
      
      function SendValues(){
        GID("attente").style="visibility: visible;";
        var S= Cweb_FondH + RS +Cweb_FondM +RS + Cweb_Texte + RS ;
        S +=  Cweb_FondS + RS +Cweb_TexteS +RS;
        S +=  Cweb_FondB + RS +Cweb_BordB +RS;
        S +=  Cweb_FondR1 + RS + Cweb_FondR2 + RS +Cweb_TexteR +GS;
        S +=  Cdisp_Fond + RS + Cdisp_Texte + RS + Cdisp_Ligne +RS + Cdisp_Graph +RS + Cdisp_Ouvre +RS;
        S +=  Cdisp_W5000 + RS + Cdisp_W_500 + RS + Cdisp_W___0 + RS + Cdisp_w_500 + RS + Cdisp_w5000 ;
        S="?lesparas="+clean(S);
        var xhttp = new XMLHttpRequest();
          xhttp.onreadystatechange = function() { 
            if (this.readyState == 4 && this.status == 200) {
              var retour=this.responseText;
              location.reload();
            }         
          };
          xhttp.open('GET', 'CouleursUpdate'+S, true);
          xhttp.send();       
      }
      
      function readCouleur(){
        Cweb_FondH=GID('Cweb_FondH').value;
        Cweb_FondM=GID('Cweb_FondM').value;
        Cweb_Texte=GID('Cweb_Texte').value;
        Cweb_FondS=GID('Cweb_FondS').value;
        Cweb_TexteS=GID('Cweb_TexteS').value;
        Cweb_FondB=GID('Cweb_FondB').value;
        Cweb_BordB=GID('Cweb_BordB').value;
        Cweb_FondR1=GID('Cweb_FondR1').value;
        Cweb_FondR2=GID('Cweb_FondR2').value;
        Cweb_TexteR=GID('Cweb_TexteR').value;
        Cdisp_Fond=GID('Cdisp_Fond').value;
        Cdisp_Texte=GID('Cdisp_Texte').value;
        Cdisp_Ligne = GID('Cdisp_Ligne').value;
        Cdisp_Graph = GID('Cdisp_Graph').value;
        Cdisp_Ouvre = GID('Cdisp_Ouvre').value;
        Cdisp_W5000 = GID('Cdisp_W5000').value;
        Cdisp_W_500 = GID('Cdisp_W_500').value;
        Cdisp_W___0 = GID('Cdisp_W___0').value;
        Cdisp_w_500 = GID('Cdisp_w_500').value;
        Cdisp_w5000 = GID('Cdisp_w5000').value;
        setCouleur();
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
        setBoColorQuery('table',Cweb_BordB);
        setBoColorQuery('.Boutons',Cweb_BordB);
        setBoColorQuery('.Boutons2',Cweb_BordB);

        GID("Cweb_FondH").value =Cweb_FondH;
        GID("Cweb_FondM").value =Cweb_FondM;
        GID("Cweb_Texte").value =Cweb_Texte;
        GID("Cweb_FondS").value =Cweb_FondS;
        GID("Cweb_TexteS").value =Cweb_TexteS;
        GID("Cweb_FondB").value =Cweb_FondB;
        GID("Cweb_BordB").value =Cweb_BordB;
        GID("Cweb_FondR1").value =Cweb_FondR1;
        GID("Cweb_FondR2").value =Cweb_FondR2;
        GID("Cweb_TexteR").value =Cweb_TexteR;
        GID("Cweb_FondR1").value =Cweb_FondR1;
        GID("Cdisp_Fond").value =Cdisp_Fond;
        GID("Cdisp_Texte").value =Cdisp_Texte;
        GID("Cdisp_Ligne").value =Cdisp_Ligne;
        GID("Cdisp_Graph").value =Cdisp_Graph;
        GID("Cdisp_Ouvre").value =Cdisp_Ouvre;
        GID("Cdisp_W5000").value =Cdisp_W5000;
        GID("Cdisp_W_500").value =Cdisp_W_500;
        GID("Cdisp_W___0").value =Cdisp_W___0;
        GID("Cdisp_w_500").value =Cdisp_w_500;
        GID("Cdisp_w5000").value =Cdisp_w5000;
      }
      
      
    </script>
  </body></html>
)====";

