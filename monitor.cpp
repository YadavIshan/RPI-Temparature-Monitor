#include <iostream>
#include <fstream>
#include <string>
#include <thread>
#include <chrono>
#include <curl/curl.h>

using namespace std;

// --- CONFIGURATION ---
const float THRESHOLD = 60.0;
const int CONSECUTIVE_LIMIT = 5;
const int CHECK_INTERVAL = 180; // 3 minutes
const int COOLDOWN_SECONDS = 3600; // 1 hour cooldown
const string TOPIC_URL = "https://ntfy.sh/pi-temp-alert-99x"; // Update this!

void sendAlert(float temp) {
    CURL* curl = curl_easy_init();
    if(curl) {
        string msg = "Warning: Pi Temp is " + to_string(temp).substr(0,4) + "C!";
        curl_easy_setopt(curl, CURLOPT_URL, TOPIC_URL.c_str());
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, msg.c_str());
        
        struct curl_slist *headers = NULL;
        headers = curl_slist_append(headers, "Title: High Temp Alert");
        headers = curl_slist_append(headers, "Priority: 5"); 
        headers = curl_slist_append(headers, "Tags: warning,fire");
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

        curl_easy_perform(curl);
        curl_easy_cleanup(curl);
        cout << ">>> Notification sent to iPhone!" << endl;
    }
}

float getTemp() {
    ifstream file("/sys/class/thermal/thermal_zone0/temp");
    int raw = 0; 
    if (file >> raw) {
        file.close();
        return raw / 1000.0f;
    }
    return 0.0f;
}

int main() {
    int breaches = 0;
    // Fix: Explicit chrono namespace for the time point
    auto lastAlertTime = chrono::system_clock::now() - chrono::seconds(COOLDOWN_SECONDS);

    cout << "Monitoring started. Checking every " << CHECK_INTERVAL << "s..." << endl;

    while(true) {
        float currentTemp = getTemp();
        auto now = chrono::system_clock::now();
        
        if (currentTemp > THRESHOLD) {
            breaches++;
            cout << "Temp: " << currentTemp << "C (Count: " << breaches << "/5)" << endl;
        } else {
            if (breaches > 0) cout << "Temp cooled down to " << currentTemp << "C. Resetting counter." << endl;
            breaches = 0;
        }

        if (breaches >= CONSECUTIVE_LIMIT) {
            auto elapsed = chrono::duration_cast<chrono::seconds>(now - lastAlertTime).count();
            if (elapsed >= COOLDOWN_SECONDS) {
                sendAlert(currentTemp);
                lastAlertTime = now;
            } else {
                cout << "Threshold met, but in cooldown (" << (COOLDOWN_SECONDS - elapsed) << "s left)." << endl;
            }
            breaches = 0; 
        }

        // Fix: Added explicit std::chrono::seconds
        this_thread::sleep_for(chrono::seconds(CHECK_INTERVAL));
    }
    return 0;
}