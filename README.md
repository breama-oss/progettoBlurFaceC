# Strumenti per rilevamento e offuscamento volti (YuNet & OpenCV)

Questo progetto C++ utilizza la libreria OpenCV per automatizzare l'anonimizzazione dei volti all'interno di file video. Sfrutta il modello di deep learning YuNet per un rilevamento dei volti veloce e preciso, applicando poi un filtro di sfocatura gaussiana di alto grado su ciascuna area rilevata.

È uno strumento per elaborare contenuti video in conformità con le normative sulla privacy.

---

## Caratteristiche Principali

* **Rilevamento ad Alte Prestazioni**: Utilizza il modello ONNX YuNet (un modello ottimizzato per il rilevamento in tempo reale) per identificare i volti in ogni frame.

* **Anonimizzazione Dati**: Applica una sfocatura gaussiana intensa (Size(45,45)) per rendere i volti irriconoscibili.

* **Elaborazione Batch**: Scansiona tutti i file video presenti nella cartella input/.

* **Output Controllato**: Salva i video anonimizzati nella cartella output/ mantenendo le proprietà originali (risoluzione, FPS, codec).

* **Monitoraggio**: Mostra una barra di progresso in console per tracciare l'avanzamento.

---

## Prerequisiti

Per compilare ed eseguire questo codice, è necessario:

* Compilatore C++: Un compilatore moderno (es. GCC, Clang, o MSVC) che supporti C++17 per l'uso di std::filesystem.

    - *Linux*: installare g++ tramite il pacchetto build-essential
        ```bash
        sudo apt update
        sudo apt install build-essential
        ```
        
        Per verificare:
        ```bash
        g++ --version
        ```

    - *macOS*: installare Xcode Command Line Tools
        ```bash
        xcode-select --install
        ```

        Per verificare:
        ```bash
        clang++ --version
        ```

    - *Windows*: installare [Visual Studio Build Tools](https://visualstudio.microsoft.com/it/downloads/?q=build+tools) da Microsoft Store

* OpenCV: La libreria OpenCV (versione 4.x o superiore) installata e configurata. Sono richiesti i moduli core, imgproc, videoio, e face.

    - *Linux*: 
        ```bash
        sudo apt install libopencv-dev
        ```
    - *macOS*:
        ```bash
        brew install opencv
        ```
    - *Windows*: installare [OpenCV ufficiale](https://opencv.org/releases/)

* Modello YuNet ONNX: Il file pre-addestrato del modello yunet.onnx deve essere posizionato nella stessa directory dell'eseguibile compilato.
Esso dovrebbe essere già presente all'interno del progetto con il nome di "yunet.onnx". Nel caso sia assente, il modello può essere scaricato da [repository ufficiali di OpenCV](https://github.com/opencv/opencv_zoo/blob/main/models/face_detection_yunet/face_detection_yunet_2023mar.onnx).

---

## Struttura della Cartella

Il programma si aspetta la seguente struttura di directory:
```bash
.
├── faceblur (eseguibile C++ compilato)
├── yunet.onnx         # Modello di rilevamento facciale
├── input/             # Inserisci qui i video da elaborare
│   ├── primo_video.mp4 
│   └── secondo_video.avi
└── output/            # I video anonimizzati verranno salvati qui
```

---

## Istruzioni per l'Uso

1. **Setup**

    Crea le cartelle input e output se non sono già presenti.

    ```bash
    mkdir input
    mkdir output
    ```
        
    Copia i video che vuoi processare nella cartella input/.

    Assicurati che yunet.onnx sia nella directory principale del progetto.

2. **Compilazione (Esempio)**

    Se utilizzi un ambiente Linux o macOS con pkg-config configurato:

    ```bash
    g++ -std=c++17 main.cpp -o faceblur $(pkg-config --cflags --libs opencv4) -lstdc++fs
    ```

    Oppure:

    ```bash
    mkdir build (se non hai già una cartella build)
    cd build
    cmake ..
    cmake --build .
    cd .. --> con questo assicurati di essere in /progettoBlurFaceC
    ```


3. **Esecuzione**

    Avvia l'eseguibile:

    ```bash
    ./faceblur
    ```

    Se l'eseguibile non ha permessi di esecuzione:

    ```bash
    chmod +x faceblur
    ```

    E poi di nuovo:

    ```bash
    ./faceblur
    ```

4. **Risultato**

I video anonimizzati verranno salvati in output/ con lo stesso nome del file originale. La console mostrerà l'avanzamento:

```bash
Processo: input/primo_video.mp4 → output/primo_video.mp4
[===========================================>......] 85% 
...
Elaborazione terminata!
```

---

### Dettagli 


1. **Processo iterazione dei file e setup modello**

    La funzione main itera su ogni elemento in INPUT_DIR.

    Inizializza VideoCapture, ottiene i metadati del video (width, height, fps, totalFrames).

    Carica il modello ONNX e lo inizializza con le dimensioni iniziali del frame.


2. **Loop di Rilevamento**

    Legge un frame (cap.read(frame)).

    Aggiorna la dimensione di input di YuNet (net->setInputSize).

    Esegue il rilevamento (net->detect(frame, faces)).


3. **Anonimizzazione** 

    Per ogni volto rilevato:

    Calcola il rettangolo Rect faceBox.

    Converte le coordinate all'interno del frame (faceBox &= Rect(0, 0, ...)).

    Estrae la ROI, cioè la regione d'interesse (Mat roi = frame(faceBox)).

    Sfoca la ROI (inplace) con GaussianBlur(roi, roi, Size(45,45), 0).

    Output: Scrive il frame modificato nel file di output (writer.write(frame)).

    Pulizia: Rilascia le risorse (cap.release(), writer.release()).

## Licenza

Questo progetto è distribuito sotto la **Licenza MIT**.
