// OBELISK Core Module v1.0
// Compile with Emscripten: emcc core.cpp -o core.js -s WASM=1 -s EXPORTED_FUNCTIONS='["_init","_generateSignal","_processSpectrum"]' -s EXPORTED_RUNTIME_METHODS='["ccall","cwrap"]'

#include <emscripten.h>
#include <cmath>
#include <cstdlib>

extern "C" {
    // Initialize random seed
    EMSCRIPTEN_KEEPALIVE
    void init() {
        srand(42);
    }

    // Generate realistic traffic signal (MB/s)
    // t: time in ms, base: base traffic, noise: noise level
    EMSCRIPTEN_KEEPALIVE
    float generateSignal(int t, float base, float noise) {
        float signal = base;
        signal += sin(t * 0.001) * 0.5f;
        signal += sin(t * 0.003) * 0.3f;
        signal += ((rand() % 100) / 100.0f - 0.5f) * noise;
        return signal > 0.1f ? signal : 0.1f;
    }

    // Process spectrum data for audio visualization
    // input: float array of size n, output: float array of size n/2 (magnitudes)
    EMSCRIPTEN_KEEPALIVE
    void processSpectrum(float* input, float* output, int n) {
        int half = n / 2;
        for(int i = 0; i < half; i++) {
            float real = input[i];
            float imag = input[i + half];
            output[i] = sqrt(real * real + imag * imag);
        }
    }

    // Risk score algorithm based on permissions and strings
    EMSCRIPTEN_KEEPALIVE
    int calculateRisk(int permCount, int suspiciousCount, int libCount) {
        int score = 0;
        score += permCount * 3;
        score += suspiciousCount * 8;
        score += libCount * 4;
        return score > 100 ? 100 : score;
    }

    // Encrypt simple string (XOR with key)
    EMSCRIPTEN_KEEPALIVE
    void encrypt(char* data, int len, char key) {
        for(int i = 0; i < len; i++) {
            data[i] ^= key;
        }
    }
}
