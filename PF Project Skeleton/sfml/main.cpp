int main(int argc, char* argv[]) {
    cout <<endl;
    cout << "          \n SWITCHBACK RAILS SIMULATOR  "<<endl;
    cout << "             Railway Management System     "<<endl;
    cout << endl;
    
    const char* filename = "easy_level.lvl";
    
    if (argc >= 2) {
        filename = argv[1];
    }
    initializeSimulationState();
    
    cout << "Loading level: " << filename << endl;
    if (!loadLevelFile(filename)) {
        cout << " Failed to load level file!" << endl;
        return 1;
    }
    cout << " Initializing log files..." << endl;
    initializeLogFiles();
    cout << " Initializing simulation..." << endl;
    initializeSimulation();
    cout << "\ Starting simulation" << endl;
    const int MAX_TICKS = 20;
    int tick = 0;
    
    while (!isSimulationComplete() && tick < MAX_TICKS) {
        simulateOneTick();
        tick++;
    }
    cout <<endl;
    cout << "              SIMULATION COMPLETE"<<endl;
    cout <<endl;
    cout << " FINAL RESULTS:"<<endl;
    cout << "   Total Ticks: " << g_current_tick << endl;
    cout << "   Trains Delivered: " << g_trains_delivered << "/" << g_numtrains << endl;
    cout << "   Trains Crashed: " << g_trains_crashed << endl;
    cout << "   Success Rate: " 
         << (g_numtrains > 0 ? (g_trains_delivered * 100.0 / g_numtrains) : 0) 
         << "%\n" << endl;
    writeMetrics();
    return 0;
}