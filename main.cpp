#include <opencv2/opencv.hpp>
#include <opencv2/face.hpp>
#include <filesystem>
#include <iostream>

using namespace cv;
using namespace cv::face;
namespace fs = std::filesystem;

#define INPUT_DIR  "input"
#define OUTPUT_DIR "output"

// -------------------------------
// Barra di progresso
// -------------------------------
void printProgressBar(double progress) {
    int barWidth = 50;
    std::cout << "\r[";

    int pos = barWidth * progress;
    for (int i = 0; i < barWidth; i++) {
        if (i < pos) std::cout << "=";
        else if (i == pos) std::cout << ">";
        else std::cout << " ";
    }

    std::cout << "] " << int(progress * 100.0) << "%";
    std::cout.flush();
}

int main() {

    // -----------------------------------------
    // 1. Scansione cartella input
    // -----------------------------------------
    for (const auto &entry : fs::directory_iterator(INPUT_DIR)) {
        if (!entry.is_regular_file()) continue;

        std::string input_path = entry.path().string();
        std::string output_path = std::string(OUTPUT_DIR) + "/" + entry.path().filename().string();

        std::cout << "\nProcesso: " << input_path << " → " << output_path << std::endl;

        // -----------------------------------------
        // 2. Apertura video
        // -----------------------------------------
        VideoCapture cap(input_path);
        if (!cap.isOpened()) {
            std::cerr << "Errore apertura video: " << input_path << std::endl;
            continue;
        }

        int width  = (int)cap.get(CAP_PROP_FRAME_WIDTH);
        int height = (int)cap.get(CAP_PROP_FRAME_HEIGHT);
        double fps = cap.get(CAP_PROP_FPS);
        int totalFrames = (int)cap.get(CAP_PROP_FRAME_COUNT);

        // -----------------------------------------
        // 3. Caricamento modello YuNet
        // -----------------------------------------
        Ptr<FaceDetectorYN> net = FaceDetectorYN::create(
            "yunet.onnx",
            "",
            Size(width, height),
            0.3f,
            0.3f,
            5000
        );

        if (net == nullptr) {
            std::cerr << "Errore nel caricamento del modello YuNet!" << std::endl;
            return -1;
        }

        // -----------------------------------------
        // 4. Writer video in output
        // -----------------------------------------
        VideoWriter writer(
            output_path,
            VideoWriter::fourcc('m','p','4','v'),
            fps,
            Size(width, height)
        );

        if (!writer.isOpened()) {
            std::cerr << "Errore creazione video di output!" << std::endl;
            continue;
        }

        // -----------------------------------------
        // 5. Elaborazione frame per frame
        // -----------------------------------------
        Mat frame;
        int currentFrame = 0;

        while (cap.read(frame)) {

            net->setInputSize(Size(frame.cols, frame.rows));

            Mat faces;
            net->detect(frame, faces);

            // applicazione blur con box espanso
            for (int i = 0; i < faces.rows; i++) {
                float x = faces.at<float>(i, 0);
                float y = faces.at<float>(i, 1);
                float w = faces.at<float>(i, 2);
                float h = faces.at<float>(i, 3);

                // Espansione del box per includere i capelli
                float expansionTop = 0.6f;    // 60% in alto per i capelli
                float expansionSides = 0.3f;  // 30% ai lati
                float expansionBottom = 0.2f; // 20% in basso per il collo

                float newX = x - (w * expansionSides);
                float newY = y - (h * expansionTop);
                float newW = w * (1.0f + 2 * expansionSides);
                float newH = h * (1.0f + expansionTop + expansionBottom);

                Rect faceBox(newX, newY, newW, newH);

                // clamping per restare dentro i confini dell'immagine
                faceBox &= Rect(0, 0, frame.cols, frame.rows);

                if (faceBox.width > 0 && faceBox.height > 0) {
                    Mat roi = frame(faceBox);
                    GaussianBlur(roi, roi, Size(45,45), 0);
                }
            }

            writer.write(frame);

            currentFrame++;
            printProgressBar((double)currentFrame / totalFrames);
        }

        std::cout << std::endl;

        cap.release();
        writer.release();
    }

    std::cout << "\nElaborazione terminata!" << std::endl;
    return 0;
}