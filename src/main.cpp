#include "structures.h"
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

void printComparisonTable(const SimulationResult& fcfs,
                          const SimulationResult& rr,
                          const SimulationResult& improved,
                          int quantum) {
    std::cout << "\n=========================================================================================\n";
    std::cout << "                   BANG SO SANH HIEU NANG DIEU PHOI CPU (q = " << quantum << ")\n";
    std::cout << "=========================================================================================\n";
    std::cout << std::left << std::setw(32) << "Thuat toan"
              << std::right << std::setw(15) << "Cho TB"
              << std::setw(16) << "Luu lai TB"
              << std::setw(15) << "Dap ung TB"
              << std::setw(11) << "Doi TT" << "\n";
    std::cout << "-----------------------------------------------------------------------------------------\n";

    auto printRow = [](const SimulationResult& res) {
        std::cout << std::left << std::setw(32) << res.algorithmName.substr(0, 31)
                  << std::right << std::fixed << std::setprecision(2)
                  << std::setw(15) << res.avgWaitingTime
                  << std::setw(16) << res.avgTurnaroundTime
                  << std::setw(15) << res.avgResponseTime
                  << std::setw(11) << res.contextSwitches << "\n";
    };

    printRow(fcfs);
    printRow(rr);
    printRow(improved);
    std::cout << "=========================================================================================\n";
}

int main() {
    std::vector<Process> processes;
    int quantum = 2;
    std::string currentFile = "tests/sample.txt";
    bool hasData = readInputFile(currentFile, processes, quantum);

    int choice = -1;
    while (choice != 0) {
        std::cout << "\n================ MO PHONG DIEU PHOI TIEN TRINH CPU ================\n";
        std::cout << "File hien tai : " << (hasData ? currentFile : "Chua nap du lieu hop le")
                  << " | So tien trinh: " << processes.size()
                  << " | Quantum (q) = " << quantum << "\n";
        std::cout << "-------------------------------------------------------------------\n";
        std::cout << "1. Nap file du lieu dau vao moi\n";
        std::cout << "2. Thay doi luong tu thoi gian (q)\n";
        std::cout << "3. Chay thuat toan FCFS\n";
        std::cout << "4. Chay thuat toan Round Robin (RR)\n";
        std::cout << "5. Chay thuat toan Cai tien (SRTF)\n";
        std::cout << "6. Chay va SO SANH ca 3 thuat toan\n";
        std::cout << "0. Thoat chuong trinh\n";
        std::cout << "Chon chuc nang: ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "[Loi] Vui long nhap mot so hop le!\n";
            continue;
        }

        if (choice == 0) {
            std::cout << "Da thoat chuong trinh.\n";
            break;
        }

        if (choice == 1) {
            std::cout << "Nhap duong dan file (VD: tests/cpu10.txt): ";
            std::cin >> currentFile;
            std::vector<Process> tempProcesses;
            int tempQ = quantum;
            if (readInputFile(currentFile, tempProcesses, tempQ)) {
                processes = tempProcesses;
                quantum = tempQ;
                hasData = true;
                std::cout << "[OK] Nap thanh cong " << processes.size()
                          << " tien trinh (q mac dinh = " << quantum << ").\n";
            } else {
                std::cout << "[Tu choi] Du lieu file khong hop le hoac khong mo duoc file!\n";
            }
            continue;
        }

        if (choice == 2) {
            int newQ;
            std::cout << "Nhap luong tu thoi gian q moi (q > 0): ";
            if (std::cin >> newQ && newQ > 0) {
                quantum = newQ;
                std::cout << "[OK] Da cap nhat q = " << quantum << "\n";
            } else {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "[Loi] Luong tu q phai la so nguyen duong (> 0)!\n";
            }
            continue;
        }

        if (!hasData || processes.empty()) {
            std::cout << "[Canh bao] Chua co du lieu hop le. Hay chon muc 1 de nap file!\n";
            continue;
        }

        switch (choice) {
            case 3: {
                SimulationResult res = runFCFS(processes);
                displayResult(res);
                break;
            }
            case 4: {
                SimulationResult res = runRoundRobin(processes, quantum);
                displayResult(res);
                break;
            }
            case 5: {
                SimulationResult res = runImproved(processes, quantum);
                displayResult(res);
                break;
            }
            case 6: {
                SimulationResult resFCFS = runFCFS(processes);
                SimulationResult resRR = runRoundRobin(processes, quantum);
                SimulationResult resImp = runImproved(processes, quantum);
                printComparisonTable(resFCFS, resRR, resImp, quantum);
                break;
            }
            default:
                std::cout << "[Loi] Lua chon khong ton tai!\n";
                break;
        }
    }

    return 0;
}
