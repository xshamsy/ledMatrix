#include <WiFi.h>
#include <ESPmDNS.h>

const char ssid[]= "TP-Link_731A";
const char password[] = "66731986";

WiFiServer server(80);

void setup() {
  Serial.begin(9600);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    //Serial.print(".");
  }
  //Serial.println("IP address: ");
  //Serial.println(WiFi.localIP());
  
  //così posso trovare la scheda anche all'indirizzo
  // http://esp32.local/
  //if (MDNS.begin("esp32")) {
    //Serial.println("Abilito: http://esp32.local/");
//}
  
  server.begin();
}

void loop(){
  WiFiClient client = server.available();   // Listen for incoming clients
  if (client) {    
    String header;
    String currentLine = ""; 
    while (client.connected()) {
      if (client.available()) {             // if there's bytes to read from the client,
        char c = client.read();             // read a byte, then
        //Serial.write(c); 
        header += c;
        if (c == '\n') {
          if (currentLine.length() == 0) {
            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:text/html");
            client.println("Connection: close");
            client.println();

            if(header[5] == ' ') {
              for(int i=5; i<41; i++) {
                header[i]='0';
              }
            }
            Serial.println();
            for(int i=5; i<41; i++) {
              Serial.print(header[i]);
            }

            client.println("<!DOCTYPE html>");
            client.println("<html>");
            client.println("  <head>"); 
            client.println("    <title>ESP Web Server</title>");
            client.println("    <meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">");
            client.println("    <link rel=\"icon\" href=\"data:,\">");
            client.println("    <style>"); 
            client.println("      html {");
            client.println("        font-family: Helvetica;"); 
            client.println("        display: inline-block;"); 
            client.println("        margin: 0px auto;"); 
            client.println("        text-align: center;");
            client.println("      }");
            client.println("      h1 {");
            client.println("        color: #0F3376;"); 
            client.println("        padding: 2vh;");
            client.println("      }");
            client.println("      p {");
            client.println("        font-size: 0.3rem;");
            client.println("      }");
            client.println("      .button {");
            client.println("        display: inline-block;"); 
            client.println("        background-color: #edeade; /* colore di base bianco perla */");
            client.println("        border: none;"); 
            client.println("        border-radius: 10px;"); 
            client.println("        color: black;"); 
            client.println("        padding: 35px 35px;"); 
            client.println("        text-decoration: none;"); 
            client.println("        font-size: 30px;"); 
            client.println("        margin: 3px;"); 
            client.println("        cursor: pointer;");
            client.println("      }");
            client.println("      .button2 {");
            client.println("        background-color: #ff3131; /* colore di base bianco perla */");
            client.println("      }");
            client.println("      .button:hover {");
            client.println("        background-color: #ffcccc; /* colore al passaggio del cursore rosso chiaro */");
            client.println("      }");
            client.println("      .button.active {");
            client.println("        background-color: #ff3131; /* colore al clic rosso */");
            client.println("      }");
            client.println("      #done {");
            client.println("        background-color: #32CD32; /* colore del pulsante \"done\" verde */");
            client.println("        padding: 15px 30px;");
            client.println("        margin-top: 30px;"); 
            client.println("        font-size: 20px;");
            client.println("      }");
            client.println("      #reset {");
            client.println("        background-color: red; /* colore del pulsante \"done\" verde */");
            client.println("        padding: 15px 30px;");
            client.println("        margin: 10px;"); 
            client.println("        font-size: 20px;");
            client.println("      }");
            client.println("      #done:hover {");
            client.println("        background-color: #98FB98;");
            client.println("      }");

            client.println("    </style>");
            client.println("  </head>");
            client.println("  <body>"); 
            client.println("    <h1>Led Matrix</h1>");
            
            int j=5;
            for(int k=0; k<36; k++) {
              if(k%6==0)
                client.println("    <p>");
                if(header[j] == '0') {
                  client.println("      <button id=\"");
                  client.println(k);
                  client.println("\"class=\"button\"> </button>");
                }
                else if(header[j] == '1') {
                  client.println("      <button id=\"");
                  client.println(k);
                  client.println("\"class=\"button button2\"> </button>");  
                }              
                if((k+1)%6 == 0)
                  client.println("    <p>");
                j++;
            }
            client.println("    <p>");
            client.println("      <a id=\"done\" class=\"button\" href=\"\">Done</a>");
            client.println("    </p>");
            client.println("    <p>");
            client.println("      <a id=\"reset\" class=\"button\" href=\"/000000000000000000000000000000000000\">Reset</a>");
            client.println("    </p>");
            client.println("    <script>");

            client.println("      // Funzione per gestire il clic del pulsante");
            client.println("      function toggleButtonColor(event) {");
            client.println("        event.target.classList.toggle('active');");
            client.println("      }");
            client.println("      // Aggiungi l'event listener per ogni pulsante");
            client.println("      document.querySelectorAll('.button').forEach(button => {");
            client.println("        button.addEventListener('click', toggleButtonColor);");
            client.println("      });");

            client.println("document.getElementById('done').addEventListener('click', function() {");
            client.println("  let vector = Array(36).fill(0);"); // Inizializza un array 'vector' di 36 elementi a 0
            client.println("  document.querySelectorAll('.button.active').forEach(button => {");
            client.println("    let id = button.id;");
            client.println("    let index = parseInt(id);");
            client.println("    vector[index] = 1;"); // Imposta a 1 gli elementi corrispondenti ai pulsanti attivi
            client.println("  });");
            client.println("  let url = '/';"); // Definisci l'URL base
            client.println("  url += vector.join('');"); // Concatena l'array 'vector' all'URL
            client.println("  document.getElementById('done').href = url;"); // Assegna l'URL come href del pulsante "Done"
            client.println("});");

            client.println("        console.log('Vector:', vector);");

            client.println("    </script>");
            client.println("  </body>");
            client.println("</html>");

            // The HTTP response ends with another blank line
            client.println();

            // Break out of the while loop
            break;
            
            
          } else {
            currentLine = "";  
          }
          
        } else if (c != '\r') {  // if you got anything else but a carriage return character,
          currentLine += c;      // add it to the end of the currentLine
        }
      }
    }  
    client.stop();
    //Serial.println("Client disconnected.");    
  }
}
