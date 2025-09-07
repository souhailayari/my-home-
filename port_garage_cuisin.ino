#include <Keypad.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>
#include <Stepper.h>
#include <IRremote.h>
// Configuration du moteur pas à pas
const int stepsPerRevolution = 1200;  // nombre de pas par révolution
Stepper myStepper(stepsPerRevolution, 44, 46, 48, 50); // Définition des broches du moteur pas à pa
const int RECV_PIN = 24;
IRrecv irrecv(RECV_PIN);
// Définition des broches
const int capteurGazPin = A0; // Connectez le capteur de gaz à la broche analogique A0
const int venPin = 13;         // Connectez la ven à la broche numérique 13


// Configuration du clavier numérique
const byte ROWS = 4;
const byte COLS = 4;
byte rowPins[ROWS] = {9, 8, 7, 6};
byte colPins[COLS] = {5, 4, 3, 2};
char keys[ROWS][COLS] = {
  {'#','9','6','3'},
  {'D','C','B','A'},
  {'7','8','5','2'},
  {'*','0','4','1'}
};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// Configuration de l'écran LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Configuration du servomoteur
Servo servo;
const int servoPin = 11;

// Mot de passe pour déverrouiller la porte
const String password = "1234";
String enteredPassword;

void setup() {
  irrecv.enableIRIn(); // Activer la réception IR
  pinMode(venPin, OUTPUT); // Configure la broche de la LED en tant que sortie
  servo.attach(servoPin);
  servo.write(145); // Position initiale du servomoteur

  lcd.init(); // initialiser l'écran LCD
  lcd.backlight(); // allumer le rétroéclairage
  lcd.print("Enter Password:");

  Serial.begin(9600);
}

void loop() {
  if (irrecv.decode()) 
  {
    Serial.println(irrecv.decodedIRData.decodedRawData); 
   if(irrecv.decodedIRData.decodedRawData==3877175040){
    Serial.println("Avancer");
    myStepper.setSpeed(15);
    myStepper.step(stepsPerRevolution);
    //delay(100);
  }
   if(irrecv.decodedIRData.decodedRawData==2907897600)
   {
    Serial.println("Reculer");
    // Rotation arrière (CCW) à 10 RPM
    myStepper.setSpeed(15);
    myStepper.step(-stepsPerRevolution);
   // delay(100);
  }

    //delay(1000);
    irrecv.resume(); // Correction de l'appel à la méthode resume()
  }
  // Lit la valeur analogique du capteur de gaz
  int valeurCapteurGaz = analogRead(capteurGazPin);
  
  // Affiche la valeur lue sur le moniteur série
  Serial.print("Valeur du capteur de gaz : ");
  Serial.println(valeurCapteurGaz);
  
  // Si la valeur dépasse un seuil, allume la LED, sinon l'éteint
  if (valeurCapteurGaz > 150) { // Modifier 500 selon vos besoins
    digitalWrite(venPin, HIGH); // active  la ven
  } else {
    digitalWrite(venPin, LOW); // desactive la ven
  }
  
 // delay(1000); // Attend une seconde avant la prochaine lecture
  
  char key = keypad.getKey();

  if (key) {
    enteredPassword += key;
    lcd.setCursor(0, 1); // Déplacer le curseur à la deuxième ligne
    lcd.print(enteredPassword);
    
    if (enteredPassword.length() == password.length())
     {
      if (enteredPassword == password)
       {
        lcd.clear();
        lcd.print("Access Granted");
        servo.write(45); // Ouvrir la porte
        delay(5000); // Laisser la porte ouverte pendant 5 secondes
        servo.write(145); // Fermer la porte
        lcd.clear();
        lcd.print("Enter Password:");
      } 
      else 
      {
        lcd.clear();
        lcd.print("Access Denied");
        delay(2000); // Afficher le message pendant 2 secondes
        lcd.clear();
        lcd.print("Enter Password:");
      }
      enteredPassword = ""; // Réinitialiser le mot de passe entré
    }
  }
}
