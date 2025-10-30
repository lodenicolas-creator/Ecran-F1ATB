//***************************************************
// Page HTML et Javascript mise à jour du code par OTA
//***************************************************
const char *OtaHtml = R"====(
  <!doctype html>
  <html><head><meta charset="UTF-8">
  <link rel="stylesheet" href="commun.css">
  <style>
    body{max-width:1000px;}
    input {font-size:20px;}
    .liste{display:flex;justify-content:center;text-align:left;} 
    .Bparametres{border:inset 10px;}
    .Bota{border:inset 6px;}
  </style>
  <script src="/CommunJS"></script>
  <script src='https://ajax.googleapis.com/ajax/libs/jquery/3.2.1/jquery.min.js'></script>

  </head>
  <body onload="LoadCouleur();LoadPara();">
  <div class='onglets'><div class='Boutons'><a href='/'>Accueil</a></div><div class='Bparametres Boutons'><a href='/Para'>Param&egrave;tres</a></div></div>
    <div class='onglets2'><div class='Boutons2'><a href='/Para'>Généraux</a></div><div class='Boutons2'><a href='/Couleurs'>Couleurs</a></div><div class='Boutons2 Bota'><a href='/OTA'>Mise à jour par OTA</a></div></div>
    <h2 >Web OTA</h2>
    <h4>Mise à jour par Wifi</h4>
    <div class="liste">
      Votre version actuelle de l'afficheur du routeur : <span id ="Version_actu"></span>
    </div>
    <br>
    <div class="liste">  
      Version(s) disponible(s) :
    </div>
    <div class="liste">
      <iframe src="https://f1atb.fr/web_tool/disp_scan_dir_bin.php"  width=50% height=150px></iframe>
    </div>
    <div class="liste">
      <ul>
        <li>1 - Téléchargez sur votre ordinateur, la version binaire du logiciel de l'afficheur souhaitée <br>(Power_Remote_Display_Vxx_xx.ino.bin) en cliquant dessus</li>
        <li>2 - Cliquez sur "Choisir un fichier" et sélectionnez ce binaire sur votre ordinateur</li>
        <li>3 - Cliquez sur "Mettre à jour"</li>
      </ul>
    </div>
    <form method='POST' action='#' enctype='multipart/form-data' id='upload_form'>
      <input type='file' name='update' id="fichier">
      <input class='bouton' type='submit' value='Mettre à jour'>
    </form>
    <div id='prg'>progression: 0%</div>
    <script>
          $('form').submit(function(e){
            e.preventDefault();
            var form = $('#upload_form')[0];
            var data = new FormData(form);
            
            $.ajax({
              url: '/update',
              type: 'POST',
              data: data,
              contentType: false,
              processData:false,
              xhr: function() {
              var xhr = new window.XMLHttpRequest();
              xhr.upload.addEventListener('progress', function(evt) {
              if (evt.lengthComputable) {
              var per = evt.loaded / evt.total;
              $('#prg').html('progression: ' + Math.round(per*100) + '%');
              }
              }, false);
              return xhr;
              },
              success:function(d, s) {
              console.log('succès!')
              
            },
            error: function (a, b, c) {
            }
          });
        });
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
                  GH("Version_actu",Para[3]);
                }         
              };
              xhttp.open('GET', 'ParaAjax', true);
              xhttp.send();
        }
        function setCouleur(){
        document.body.style.background='linear-gradient(' + Cweb_FondH +',' + Cweb_FondM +',' + Cweb_FondH +')';
        document.body.style.backgroundAttachment='fixed';
        document.body.style.color=Cweb_Texte;
        setColorQuery('h2',Cweb_Texte);
        setColorQuery('h4',Cweb_Texte);
        setColorQuery('.pied',Cweb_Texte);
        setColorQuery('a:link',Cweb_Texte);
        setColorQuery('a:visited',Cweb_Texte);
        setColorQuery('a:hover',Cweb_Texte);        
        setBgColorQuery('.Boutons',Cweb_FondB);
        setBgColorQuery('.Boutons2',Cweb_FondB);
        setBoColorQuery('table',Cweb_BordB);
        setBoColorQuery('.Boutons',Cweb_BordB);
        setBoColorQuery('.Boutons2',Cweb_BordB);
      }
    </script>
    <br>
    <div class='pied'><div></div><div id=adip_local></div></div> 
    <div class='pied'><div>Afficheur Version : <span id='version'></span></div><div><a href='https:F1ATB.fr' >F1ATB.fr</a></div></div>
    <br>
</body></html>
 
 )====";