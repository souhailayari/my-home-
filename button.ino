#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "El benz";
const char* password = "benz@1818";

WebServer server(80);

const int ledPins[] = { 5, 18, 19, 21, 22, 23 };
const char* username = "souhail";
const char* password_hash = "ayari";

bool loggedIn = false;

void setup() {
  Serial.begin(115200);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connexion au WiFi en cours...");
  }

  Serial.println("WiFi connecté !");
  Serial.print("Adresse IP: ");
  Serial.println(WiFi.localIP());

  for (int i = 0; i < sizeof(ledPins) / sizeof(ledPins[0]); i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], HIGH);
  }

  server.on("/", HTTP_GET, handleRoot);
  server.on("/login", HTTP_POST, handleLogin);
  server.on("/logout", HTTP_GET, handleLogout);
  server.on("/led", HTTP_GET, handleToggle);

  server.begin();
  Serial.println("Serveur démarré !");
}

void loop() {
  server.handleClient();
}

void handleRoot() {
  if (!loggedIn) {
    server.send(200, "text/html",
                "<!DOCTYPE html>"
                "<html lang='fr'>"
                "<head>"
                "    <meta charset='UTF-8'>"
                "    <meta name='viewport' content='width=device-width, initial-scale=1.0'>"
                "    <title>Page de connexion</title>"
                "    <style>"
                "        body {"
                "            font-family: Arial, sans-serif;"
                "            background-color: #f2f2f2;"
                "        }"
                "        .container {"
                "            max-width: 400px;"
                "            margin: 50px auto;"
                "            padding: 20px;"
                "            background-color: #fff;"
                "            border-radius: 8px;"
                "            box-shadow: 0 0 10px rgba(0, 0, 0, 0.1);"
                "        }"
                "        h1 {"
                "            text-align: center;"
                "            margin-bottom: 20px;"
                "        }"
                "        input[type='text'], input[type='password'] {"
                "            width: 100%;"
                "            padding: 10px;"
                "            margin-bottom: 20px;"
                "            border: 1px solid #ccc;"
                "            border-radius: 4px;"
                "            box-sizing: border-box;"
                "            font-size: 16px;"
                "        }"
                "        input[type='submit'] {"
                "            width: 100%;"
                "            padding: 10px;"
                "            border: none;"
                "            border-radius: 4px;"
                "            background-color: #4CAF50;"
                "            color: white;"
                "            font-size: 16px;"
                "            cursor: pointer;"
                "        }"
                "    </style>"
                "</head>"
                "<body>"
                "    <div class='container'>"
                "        <h1>My Home</h1>"
                "        <form action='/login' method='post'>"
                "            <label for='username'>Nom d'utilisateur:</label>"
                "            <input type='text' id='username' name='username'>"
                "            <label for='password'>Mot de passe:</label>"
                "            <input type='password' id='password' name='password'>"
                "            <input type='submit' value='Se connecter'>"
                "        </form>"
                "    </div>"
                "</body>"
                "</html>");
  } else {
    server.send(200, "text/html",
                "<!DOCTYPE html>"
                "<html lang='fr'>"
                "<head>"
                "    <meta charset='UTF-8'>"
                "    <meta name='viewport' content='width=device-width, initial-scale=1.0'>"
                "    <title>Page de contrôle des LED</title>"
                "    <style>"
                "        body {"
                "            font-family: Arial, sans-serif;"
                "            background-color: #f2f2f2;"
                "            text-align: center;"
                "        }"
                "        .container {"
                "            max-width: 600px;"
                "            margin: 50px auto;"
                "            padding: 20px;"
                "            background-color: #fff;"
                "            border-radius: 8px;"
                "            box-shadow: 0 0 10px rgba(0, 0, 0, 0.1);"
                "        }"
                "        h1 {"
                "            margin-bottom: 20px;"
                "        }"
                "        .led-button {"
                "            display: block;"
                "            width: 100%;"
                "            padding: 10px;"
                "            margin-bottom: 10px;"
                "            font-size: 18px;"
                "            text-align: center;"
                "            border: none;"
                "            border-radius: 4px;"
                "            background-color: #4CAF50;"
                "            color: white;"
                "            text-decoration: none;"
                "            cursor: pointer;"
                "        }"
                "        .logout-button {"
                "            display: block;"
                "            width: 100%;"
                "            padding: 10px;"
                "            font-size: 18px;"
                "            border: none;"
                "            border-radius: 4px;"
                "            background-color: #f44336;"
                "            color: white;"
                "            text-decoration: none;"
                "            cursor: pointer;"
                "        }"
                "    </style>"
                "</head>"
                "<body>"
                "    <div class='container'>"
                "        <h1>Page de contrôle des LED</h1>"
                "        <button class='led-button' onclick='toggleLED(0)'>Cuisine</button>"
                "        <button class='led-button' onclick='toggleLED(1)'>Salon</button>"
                "        <button class='led-button' onclick='toggleLED(2)'>Toilette</button>"
                "        <button class='led-button' onclick='toggleLED(3)'>Garage</button>"
                "        <button class='led-button' onclick='toggleLED(4)'>Chambre a coucher</button>"
                "        <button class='led-button' onclick='toggleLED(5)'>couloire</button>"
                "        <button class='logout-button' onclick='logout()'>Se déconnecter</button>"
                "    </div>"
                "    <script>"
                "        function toggleLED(led) {"
                "            var xhttp = new XMLHttpRequest();"
                "            xhttp.onreadystatechange = function() {"
                "                if (this.readyState == 4 && this.status == 200) {"
                "                    console.log('LED ' + (led + 1) + ' toggled.');"
                "                }"
                "            };"
                "            xhttp.open('GET', '/led?led=' + led, true);"
                "            xhttp.send();"
                "        }"
                "        function logout() {"
                "            window.location.href = '/logout';"
                "        }"
                "    </script>"
                "</body>"
                "</html>");
  }
}

void handleLogin() {
  String usernameInput = server.arg("username");
  String passwordInput = server.arg("password");

  if (usernameInput == username && passwordInput == password_hash) {
    loggedIn = true;
    server.sendHeader("Location", "/");
    server.send(303);
  } else {
    server.send(401, "text/plain", "Identifiants incorrects !");
  }
}

void handleLogout() {
  loggedIn = false;
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleToggle() {
  if (!loggedIn) {
    server.send(401, "text/plain", "Veuillez vous connecter !");
    return;
  }

  String ledStateParam = server.arg("led");
  int led = ledStateParam.toInt();  // Convertir en entier

  if (led >= 0 && led < sizeof(ledPins) / sizeof(ledPins[0])) {
    digitalWrite(ledPins[led], !digitalRead(ledPins[led]));  // Inverser l'état de la LED
    server.send(200, "text/plain", "Commande LED reçue !");
  } else {
    server.send(400, "text/plain", "Numéro de LED incorrect !");
  }
}