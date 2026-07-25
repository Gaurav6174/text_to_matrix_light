// ESP8266 + MAX7219 (8x8) Handwriting Display
// Replace ssid/password below.

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <MD_MAX72xx.h>
#include <SPI.h>

#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 1

#define DATA_PIN D7
#define CLK_PIN  D5
#define CS_PIN   D8

const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

ESP8266WebServer server(80);
MD_MAX72XX mx(HARDWARE_TYPE, DATA_PIN, CLK_PIN, CS_PIN, MAX_DEVICES);

const uint8_t A[8] = { B00111100, B01000010, B01000010, B01111110, B01000010, B01000010, B01000010, B00000000 };
const uint8_t B[8] = { B01111100, B01000010, B01000010, B01111100, B01000010, B01000010, B01111100, B00000000 };
const uint8_t C[8] = { B00111100, B01000010, B01000000, B01000000, B01000000, B01000010, B00111100, B00000000 };
const uint8_t D[8] = { B01111000, B01000100, B01000010, B01000010, B01000010, B01000100, B01111000, B00000000 };
const uint8_t E[8] = { B01111110, B01000000, B01000000, B01111100, B01000000, B01000000, B01111110, B00000000 };
const uint8_t F[8] = { B01111110, B01000000, B01000000, B01111100, B01000000, B01000000, B01000000, B00000000 };
const uint8_t G[8] = { B00111100, B01000010, B01000000, B01001110, B01000010, B01000010, B00111100, B00000000 };
const uint8_t H[8] = { B01000010, B01000010, B01000010, B01111110, B01000010, B01000010, B01000010, B00000000 };
const uint8_t I[8] = { B00111000, B00010000, B00010000, B00010000, B00010000, B00010000, B00111000, B00000000 };
const uint8_t J[8] = { B00011110, B00000100, B00000100, B00000100, B01000100, B01000100, B00111000, B00000000 };
const uint8_t K[8] = { B01000100, B01001000, B01010000, B01100000, B01010000, B01001000, B01000100, B00000000 };
const uint8_t L[8] = { B01000000, B01000000, B01000000, B01000000, B01000000, B01000000, B01111110, B00000000 };
const uint8_t M[8] = { B01000010, B01100110, B01011010, B01000010, B01000010, B01000010, B01000010, B00000000 };
const uint8_t N[8] = { B01000010, B01100010, B01010010, B01001010, B01000110, B01000010, B01000010, B00000000 };
const uint8_t O[8] = { B00111100, B01000010, B01000010, B01000010, B01000010, B01000010, B00111100, B00000000 };
const uint8_t P[8] = { B01111100, B01000010, B01000010, B01111100, B01000000, B01000000, B01000000, B00000000 };
const uint8_t Q[8] = { B00111100, B01000010, B01000010, B01000010, B01001010, B01000100, B00111010, B00000000 };
const uint8_t R[8] = { B01111100, B01000010, B01000010, B01111100, B01010000, B01001000, B01000100, B00000000 };
const uint8_t S[8] = { B00111100, B01000010, B01000000, B00111100, B00000010, B01000010, B00111100, B00000000 };
const uint8_t T[8] = { B01111110, B00010000, B00010000, B00010000, B00010000, B00010000, B00010000, B00000000 };
const uint8_t U[8] = { B01000010, B01000010, B01000010, B01000010, B01000010, B01000010, B00111100, B00000000 };
const uint8_t V[8] = { B01000010, B01000010, B01000010, B01000010, B01000010, B00100100, B00011000, B00000000 };
const uint8_t W[8] = { B01000010, B01000010, B01000010, B01000010, B01011010, B01100110, B01000010, B00000000 };
const uint8_t X[8] = { B01000010, B00100100, B00011000, B00011000, B00011000, B00100100, B01000010, B00000000 };
const uint8_t Y[8] = { B01000010, B00100100, B00011000, B00010000, B00010000, B00010000, B00010000, B00000000 };
const uint8_t Z[8] = { B01111110, B00000100, B00001000, B00010000, B00100000, B01000000, B01111110, B00000000 };

void drawBitmap(const uint8_t bmp[8]){
  mx.clear();
  for(int r=0;r<8;r++) mx.setRow(0,r,bmp[r]);
  mx.update();
}

void showChar(char c){
  switch(c){
    case 'A': drawBitmap(A); break;
    case 'B': drawBitmap(B); break;
    case 'C': drawBitmap(C); break;
    case 'D': drawBitmap(D); break;
    case 'E': drawBitmap(E); break;
    case 'F': drawBitmap(F); break;
    case 'G': drawBitmap(G); break;
    case 'H': drawBitmap(H); break;
    case 'I': drawBitmap(I); break;
    case 'J': drawBitmap(J); break;
    case 'K': drawBitmap(K); break;
    case 'L': drawBitmap(L); break;
    case 'M': drawBitmap(M); break;
    case 'N': drawBitmap(N); break;
    case 'O': drawBitmap(O); break;
    case 'P': drawBitmap(P); break;
    case 'Q': drawBitmap(Q); break;
    case 'R': drawBitmap(R); break;
    case 'S': drawBitmap(S); break;
    case 'T': drawBitmap(T); break;
    case 'U': drawBitmap(U); break;
    case 'V': drawBitmap(V); break;
    case 'W': drawBitmap(W); break;
    case 'X': drawBitmap(X); break;
    case 'Y': drawBitmap(Y); break;
    case 'Z': drawBitmap(Z); break;
    default: mx.clear(); mx.update();
  }
}

void handleRoot(){
  server.sendHeader("Access-Control-Allow-Origin","*");
  server.send(200,"text/plain","ESP8266 Ready");
}

void handleChar(){
  if(!server.hasArg("c")){
    server.send(400,"text/plain","Missing char");
    return;
  }
  char ch=toupper(server.arg("c")[0]);
  Serial.print("Received: ");
  Serial.println(ch);
  showChar(ch);
  server.sendHeader("Access-Control-Allow-Origin","*");
  server.send(200,"text/plain","OK");
}

void setup(){
  Serial.begin(115200);
  mx.begin();
  //mx.control(MD_MAX72XX::TEST, MD_MAX72XX::ON);  // lights ALL LEDs regardless of code (to checkup matrix)
  mx.control(MD_MAX72XX::INTENSITY,5);
  mx.clear();

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid,password);
  while(WiFi.status()!=WL_CONNECTED){
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.println(WiFi.localIP());

  server.on("/",handleRoot);
  server.on("/char",handleChar);
  server.begin();
}

void loop(){
  server.handleClient();
}
