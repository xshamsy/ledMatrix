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
  Serial.println(WiFi.localIP());
  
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
            client.println("<head>");
            client.println("<title>LedMatrix</title>");
            client.println("<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">");
            client.println("<link rel=\"icon\" href=\"data:,\">");
            client.println("<link rel=\"preconnect\" href=\"https://fonts.googleapis.com\">");
            client.println("<link rel=\"preconnect\" href=\"https://fonts.gstatic.com\" crossorigin>");
            client.println("<link href=\"https://fonts.googleapis.com/css2?family=Roboto+Mono:ital,wght@0,700;1,700&display=swap\" rel=\"stylesheet\">");
            client.println("<link href=\"https://fonts.googleapis.com/css2?family=Roboto+Mono:ital@0;1&display=swap\" rel=\"stylesheet\">");
            client.println("<link href=\"https://fonts.googleapis.com/css2?family=Rubik+Mono+One&display=swap\" rel=\"stylesheet\">");
            client.println("<style>");
            client.println(".flex-website {");
            client.println("display: flex;");
            client.println("flex-direction: row-reverse;");
            client.println("justify-content: space-around;");
            client.println("align-items: stretch;");
            client.println("margin-bottom: 6%;");
            client.println("margin-top: 2%;");
            client.println("}");
            client.println(".flex-heading {");
            client.println("display: flex;");
            client.println("justify-content: space-between;");
            client.println("align-items: baseline;");
            client.println("margin-top: -40px;");
            client.println("margin-left: 50px;");
            client.println("margin-right: 100px;");
            client.println("}");
            client.println(".title {");
            client.println("color: #0F3376;");
            client.println("font-family: \"Roboto Mono\", monospace;");
            client.println("font-weight: 700;");
            client.println("font-size: 3.5em;");
            client.println("}");
            client.println(".categories {");
            client.println("color: #0F3376;");
            client.println("font-family: \"Roboto Mono\", monospace;");
            client.println("font-weight: 400;");
            client.println("font-size: 2em;");
            client.println("}");
            client.println(".flex-buttons {");
            client.println("display: flex;");
            client.println("justify-content: flex-end;");
            client.println("flex-wrap: nowrap;");
            client.println("margin-bottom: 0.3rem;");
            client.println("margin-right: 200px;");
            client.println("gap: 3px;");
            client.println("}");
            client.println(".button {");
            client.println("background-color: #edeade;");
            client.println("border-radius: 100px;");
            client.println("border: 2px solid;");
            client.println("border-color:#0F3376;");
            client.println("padding: 42px 42px;");
            client.println("cursor: pointer;");
            client.println("}");
            client.println(".button:hover {");
            client.println("background-color: #ffcccc;");
            client.println("}");
            client.println(".button.active {");
            client.println("background-color: #ff3131;");
            client.println("}");
            client.println(".button2 {");
            client.println("background-color: #ff3131;");
            client.println("}");
            client.println(".flex-arrows {");
            client.println("display: flex;");
            client.println("justify-content: flex-end;");
            client.println("align-items: center;");
            client.println("gap: 570px;");
            client.println("margin-right: 80px;");
            client.println("margin-top: -320px;");
            client.println("}");
            client.println(".arrow {");
            client.println("background-color: #0F3376;");
            client.println("padding: 15px 25px;");
            client.println("font-size: 30px;");
            client.println("color: white;");
            client.println("border: 2px solid #0F3376;");
            client.println("border-radius: 90px;");
            client.println("margin-left: 80px;");
            client.println("cursor: pointer;");
            client.println("}");
            client.println(".arrow:hover {");
            client.println("background-color: #fdf4dc;");
            client.println("color: #0F3376;");
            client.println("border-color:#0F3376;");
            client.println("}");
            client.println(".flex-structure {");
            client.println("display: flex;");
            client.println("flex-direction: column;");
            client.println("justify-content: flex-start;");
            client.println("align-items: baseline;");
            client.println("flex-wrap: nowrap;");
            client.println("margin-left: 80px;");
            client.println("}");
            client.println(".frame {");
            client.println("color: white;");
            client.println("font-family: \"Rubik Mono One\", monospace;");
            client.println("font-weight: 400;");
            client.println("font-size: 3.5rem;");
            client.println("margin-top: -95px;");
            client.println("margin-left: 110px;");
            client.println("}");
            client.println(".description {");
            client.println("font-family: \"Roboto Mono\", monospace;");
            client.println("font-weight: 700;");
            client.println("color: #0F3376;");
            client.println("font-size: 2.5rem;");
            client.println("margin-left: 50px;");
            client.println("margin-top: 15px;");
            client.println("}");
            client.println(".name {");
            client.println("width: 350px;");
            client.println("}");
            client.println(".duration {");
            client.println("width: 175px;");
            client.println("}");
            client.println("input {");
            client.println("font-family: \"Roboto Mono\", monospace;");
            client.println("font-weight: 700;");
            client.println("text-align: center;");
            client.println("background-color: #edeade;");
            client.println("color: #0F3376;");
            client.println("font-size: 2.5rem;");
            client.println("font-weight: 400;");
            client.println("}");
            client.println(".oval {");
            client.println("background-color: #0F3376;");
            client.println("border: solid #0F3376;");
            client.println("border-radius: 90px;");
            client.println("padding: 40px 300px;");
            client.println("margin-bottom:-50px;");
            client.println("}");
            client.println(".rectangle {");
            client.println("border: 2px;");
            client.println("background-color: #fdf4dc;");
            client.println("border: solid #0F3376;");
            client.println("border-radius: 90px;");
            client.println("padding: 200px 300px;");
            client.println("}");
            client.println(".rectangle_blue {");
            client.println("text-align: center;");
            client.println("background-color: #0F3376;");
            client.println("border: solid #0F3376;");
            client.println("padding: 40px 300px;");
            client.println("margin-top: -404px;");
            client.println("}");
            client.println(".flex-add {");
            client.println("display: flex;");
            client.println("align-items: stretch;");
            client.println("justify-content: flex-start;");
            client.println("gap: 210px;");
            client.println("}");
            client.println(".add {");
            client.println("background-color: #fdf4dc;");
            client.println("padding: 20px 31px;");
            client.println("font-size: 30px;");
            client.println("color: #0F3376;");
            client.println("border: 2px solid #0F3376;");
            client.println("border-radius: 90px;");
            client.println("margin-left: 80px;");
            client.println("margin-top: -20px;");
            client.println("cursor: pointer;");
            client.println("}");
            client.println("#add:hover {");
            client.println("background-color: #25d366;");
            client.println("color: #edeade;");
            client.println("border-color:#25d366;");
            client.println("}");
            client.println("#remove:hover {");
            client.println("background-color: #ff3131;");
            client.println("color: #edeade;");
            client.println("border-color:#ff3131;");
            client.println("}");
            client.println(".flex-done {");
            client.println("flex-direction: row;");
            client.println("justify-content: flex-end;");
            client.println("flex-wrap: nowrap;");
            client.println("display: flex;");
            client.println("gap: 0px;");
            client.println("}");
            client.println(".done {");
            client.println("text-align: center;");
            client.println("padding: 20px 40px;");
            client.println("margin-top: 50px;");
            client.println("font-size: 25px;");
            client.println("color:white;");
            client.println("border: none;");
            client.println("border-radius: 100px;");
            client.println("cursor: pointer;");
            client.println("}");
            client.println("#done {");
            client.println("background-color: #25d366;");
            client.println("margin-left: 50px;");
            client.println("}");
            client.println("#reset {");
            client.println("background-color: #ff3131;");
            client.println("margin-left: 135px;");
            client.println("}");
            client.println("@media all and (max-width: 1000px) {");
            client.println(".flex-website {");
            client.println("display: flex;");
            client.println("flex-direction: column;");
            client.println("justify-content: center;");
            client.println("align-items: center;");
            client.println("margin: 0px;");
            client.println("margin-top: -10px;");
            client.println("}");
            client.println(".title {");
            client.println("font-size: 2.5em;");
            client.println("margin-top: 15px;");
            client.println("}");
            client.println(".flex-heading {");
            client.println("display: flex;");
            client.println("flex-direction: column-reverse;");
            client.println("align-items: center;");
            client.println("justify-content: center;");
            client.println("margin: 0px;");
            client.println("}");
            client.println(".categories {");
            client.println("color: #0F3376;");
            client.println("font-family: \"Roboto Mono\", monospace;");
            client.println("font-weight: 400;");
            client.println("font-size: 1.3em;");
            client.println("margin-top: -2px;");
            client.println("margin-bottom: 0px;");
            client.println("}");
            client.println(".flex-buttons {");
            client.println("display: flex;");
            client.println("align-items: center;");
            client.println("justify-content: center;");
            client.println("flex-wrap: nowrap;");
            client.println("margin: 0px;");
            client.println("margin-bottom: 0.3rem;");
            client.println("gap: 3px;");
            client.println("}");
            client.println(".button {");
            client.println("background-color: #edeade;");
            client.println("border-radius: 100px;");
            client.println("border: 2px solid;");
            client.println("border-color:#0F3376;");
            client.println("padding: 20px 20px;");
            client.println("cursor: pointer;");
            client.println("}");
            client.println(".flex-arrows {");
            client.println("display: flex;");
            client.println("justify-content: flex-end;");
            client.println("align-items: center;");
            client.println("gap: 220px;");
            client.println("margin-top: -170px;");
            client.println("}");
            client.println(".arrow {");
            client.println("background-color: #0F3376;");
            client.println("padding: 3px 10px;");
            client.println("font-size: 20px;");
            client.println("color: white;");
            client.println("border: 2px solid #0F3376;");
            client.println("border-radius: 90px;");
            client.println("cursor: pointer;");
            client.println("}");
            client.println(".arrow:hover {");
            client.println("background-color: #fdf4dc;");
            client.println("color: #0F3376;");
            client.println("border-color:#0F3376;");
            client.println("}");
            client.println(".flex-structure {");
            client.println("display: flex;");
            client.println("flex-direction: column;");
            client.println("justify-content: center;");
            client.println("align-items: center;");
            client.println("flex-wrap: nowrap;");
            client.println("margin: 0px;");
            client.println("margin-top: 190px;");
            client.println("}");
            client.println(".frame {");
            client.println("color: white;");
            client.println("font-family: \"Rubik Mono One\", monospace;");
            client.println("font-weight: 400;");
            client.println("font-size: 2rem;");
            client.println("margin-top: -50px;");
            client.println("margin-left: 0px;");
            client.println("}");
            client.println(".description {");
            client.println("font-family: \"Roboto Mono\", monospace;");
            client.println("font-weight: 700;");
            client.println("color: #0F3376;");
            client.println("font-size: 1.5rem;");
            client.println("margin-left: 0px;");
            client.println("margin-top: -10.5px;");
            client.println("}");
            client.println(".name {");
            client.println("width: 160px;");
            client.println("}");
            client.println(".duration {");
            client.println("width: 60px;");
            client.println("}");
            client.println("input {");
            client.println("font-family: \"Roboto Mono\", monospace;");
            client.println("font-weight: 700;");
            client.println("text-align: center;");
            client.println("background-color: #edeade;");
            client.println("color: #0F3376;");
            client.println("font-size: 1.5rem;");
            client.println("font-weight: 400;");
            client.println("}");
            client.println(".oval {");
            client.println("background-color: #0F3376;");
            client.println("border: solid #0F3376;");
            client.println("border-radius: 90px;");
            client.println("padding: 20px 150px;");
            client.println("margin-bottom:-25px;");
            client.println("}");
            client.println(".rectangle {");
            client.println("border: 2px;");
            client.println("background-color: #fdf4dc;");
            client.println("border: solid #0F3376;");
            client.println("border-radius: 45px;");
            client.println("padding: 100px 150px;");
            client.println("}");
            client.println(".rectangle_blue {");
            client.println("text-align: center;");
            client.println("background-color: #0F3376;");
            client.println("border: solid #0F3376;");
            client.println("padding: 20px 150px;");
            client.println("margin-top: -203px;");
            client.println("}");
            client.println(".flex-add {");
            client.println("display: flex;");
            client.println("align-items: center;");
            client.println("justify-content: center;");
            client.println("gap: 170px;");
            client.println("}");
            client.println(".add {");
            client.println("background-color: #fdf4dc;");
            client.println("padding: 1px 12.2px;");
            client.println("font-size: 30px;");
            client.println("color: #0F3376;");
            client.println("border: 2px solid #0F3376;");
            client.println("border-radius: 90px;");
            client.println("margin-left: 0px;");
            client.println("margin-top: -20px;");
            client.println("cursor: pointer;");
            client.println("}");
            client.println(".flex-done {");
            client.println("flex-direction: row;");
            client.println("justify-content: center;");
            client.println("align-items: center;");
            client.println("flex-wrap: nowrap;");
            client.println("display: flex;");
            client.println("gap: 20px;");
            client.println("margin: 0px;");
            client.println("}");
            client.println(".done {");
            client.println("text-align: center;");
            client.println("padding: 10px 20px;");
            client.println("margin-top: 30px;");
            client.println("font-size: 20px;");
            client.println("color:white;");
            client.println("border: none;");
            client.println("border-radius: 100px;");
            client.println("cursor: pointer;");
            client.println("margin-bottom: 50px;");
            client.println("}");
            client.println("}");
            client.println("</style>");
            client.println("</head>");
            client.println("<body style=\"background-color: #fdf4dc;\">");
            client.println("<div class=\"flex-heading\">");
            client.println("<div> <p class=\"title\"><u>LedMatrix</u></p> </div>");
            client.println("<div>");
            client.println("<p class=\"categories\">");
            client.println("<u>About</u>");
            client.println("<u> Guide</u>");
            client.println("<u> Credits</u>");
            client.println("</p>");
            client.println("</div>");
            client.println("</div>");
            client.println("<div class=\"flex-website\">");
            client.println("<div>");

            int j=5;
            for(int k=0; k<36; k++) {
              if(k%6==0)
                client.println("                <div class=\"flex-buttons\">");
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
                client.println("    </div>");
              j++;
            }

            client.println("<div class=\"flex-arrows\">");
            client.println("<button id=\"prec\" class=\"arrow\" href=\"/000000000000000000000000000000000000\">&lt;</button>");
            client.println("<button id=\"next\" class=\"arrow\" href=\"/000000000000000000000000000000000000\">&gt;</button>");
            client.println("</div>");
            client.println("</div>");
            client.println("<div class=\"flex-structure\">");
            client.println("<button class=\"oval\"></button>");
            client.println("<button class=\"rectangle\"></button>");
            client.println("<button class=\"rectangle_blue\"></button>");
            client.println("<div> <p class=\"frame\">Frame #1</p> </div>");
            client.println("<div>");
            client.println("<p class=\"description\">");
            client.println("<label id='nameLable' for='nameField'>Name:</label>");
            client.println("<input id='nameField' type='text' maxlength='25' class =\"name\"></input>");
            client.println("</p>");
            client.println("<p class=\"description\">");
            client.println("<label id='durationLable' for='durationField'>Duration:</label>");
            client.println("<input id='durationField' type='text' class=\"duration\"> ms</input>");
            client.println("</p>");
            client.println("</div>");
            client.println("<div class=\"flex-add\">");
            client.println("<button id=\"remove\" class=\"add\" href=\"/000000000000000000000000000000000000\">-</button>");
            client.println("<button id=\"add\" class=\"add\" href=\"/000000000000000000000000000000000000\">+</button>");
            client.println("</div>");
            client.println("<div class=\"flex-done\">");
            client.println("<a id=\"reset\" class=\"done\" href=\"/000000000000000000000000000000000000\">Reset</a>");
            client.println("<a id=\"done\" class=\"done\" href=\"\">Done</a>");
            client.println("</div>");
            client.println("</div>");
            client.println("</div>");
            client.println("<div class=\"flex-heading\">");
            client.println("<div>");
            client.println("<p class=\"categories\"><u>Privacy Policy</u></p>");
            client.println("</div>");
            client.println("<p class=\"categories\">2024 @MyAlexro @xshamsy</p>");
            client.println("</div>");
            client.println("<script>");
            client.println("function toggleButtonColor(event) {");
            client.println("event.target.classList.toggle('active');");
            client.println("}");
            client.println("document.querySelectorAll('.button').forEach(button => {");
            client.println("button.addEventListener('click', toggleButtonColor);");
            client.println("});");
            client.println("document.getElementById('done').addEventListener('click', function() {");
            client.println("let vector = Array(36).fill(0);");
            client.println("document.querySelectorAll('.button.active').forEach(button => {");
            client.println("let id = button.id;");
            client.println("let index = parseInt(id);");
            client.println("vector[index] = 1;");
            client.println("});");
            client.println("let url = '/';");
            client.println("url += vector.join('');");
            client.println("document.getElementById('done').href = url;");
            client.println("console.log('Vector:', vector);");
            client.println("});");
            client.println("</script>");
            client.println("</body>");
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
