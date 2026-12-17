#include "InputLoader.h"
#include "Engine.h"
#include <fstream>
#include <filesystem>
using namespace std;

int main(int argc, char* argv[])
{
    string path, mode="silent";
    if (argc > 1) path=argv[1];
    else {
        cout << "Input file: ";
        getline(cin,path);
        cout << "Mode (silent, console, gui; append +switch for distance table): ";
        getline(cin,mode);
        if (mode.empty()) mode="silent";
    }
    if (argc > 2) mode=argv[2];
    bool switching=mode.ends_with("+switch");
    if (switching) mode.resize(mode.size()-7);
    if (mode!="silent" && mode!="console" && mode!="gui") {
        cerr << "Unknown mode\n";
        return 1;
    }
    string error;
    InputLoader loader(switching);
    InputData* data=loader.load(path,error);
    if (!data) { cerr << error << '\n'; return 1; }
    string output=argc>3 ? argv[3] : path+".output.txt";
    int result=0;
    {
        Engine engine(*data);
        if (mode=="gui") engine.showWindow();
        // Closing the display early completes the remaining ticks silently.
        engine.run(mode=="console");
        if (filesystem::exists(output) && filesystem::equivalent(path,output)) { cerr<<"Choose a different output file\n"; result=1; }
        else {
            ofstream file(output);
            engine.writeOutput(file);
            file.close();
            if (!file) { cerr<<"Could not write "<<output<<'\n'; result=1; }
            else cout<<"Report: "<<output<<'\n';
        }
    }
    delete data;
    return result;
}
