// src/structures.h
#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <string>
#include <vector>

struct Process {
    std::string id;         // Mã tiến trình (PID)
    int arrivalTime;        // Thời điểm đến (A)
    int burstTime;          // Thời lượng CPU (B)
    int originalIndex;      // Thứ tự dòng trong file (để giữ ổn định khi A bằng nhau)
    int remainingTime;      // Thời gian còn lại
    int startTime = -1;     // Thời điểm bắt đầu chạy lần đầu
    int completionTime = 0; // Thời điểm hoàn thành
    int waitingTime = 0;    // Thời gian chờ = turnaroundTime - burstTime
    int turnaroundTime = 0; // Thời gian lưu lại = completionTime - arrivalTime
    int responseTime = 0;   // Thời gian đáp ứng = startTime - arrivalTime
};

struct GanttBlock {
    std::string processId;
    int startTime;
    int endTime;
};

struct SimulationResult {
    std::string algorithmName;
    std::vector<Process> processes;
    std::vector<GanttBlock> ganttChart;
    double avgWaitingTime = 0.0;
    double avgTurnaroundTime = 0.0;
    double avgResponseTime = 0.0;
    int contextSwitches = 0;
};

// Hàm đọc file trả về true nếu hợp lệ, false nếu dữ liệu lỗi (như file invalid)
bool readInputFile(const std::string& filename, std::vector<Process>& processes, int& defaultQuantum);

SimulationResult runFCFS(std::vector<Process> processes);
SimulationResult runRoundRobin(std::vector<Process> processes, int quantum);
SimulationResult runImproved(std::vector<Process> processes, int quantum);
void displayResult(const SimulationResult& result);

#endif
