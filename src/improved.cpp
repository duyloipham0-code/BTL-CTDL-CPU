#include "structures.h"
#include <algorithm>
#include <climits>

SimulationResult runImproved(std::vector<Process> processes, int quantum) {
    (void)quantum; // SRTF tự điều phối theo thời gian còn lại nên không phụ thuộc q cố định
    SimulationResult result;
    result.algorithmName = "Cai tien (SRTF - Shortest Remaining Time First)";
    int n = static_cast<int>(processes.size());
    if (n == 0) return result;

    // Sắp xếp ban đầu theo arrivalTime, nếu bằng nhau giữ nguyên thứ tự gốc
    std::sort(processes.begin(), processes.end(), [](const Process& a, const Process& b) {
        if (a.arrivalTime != b.arrivalTime) return a.arrivalTime < b.arrivalTime;
        return a.originalIndex < b.originalIndex;
    });

    for (auto& p : processes) {
        p.remainingTime = p.burstTime;
        p.startTime = -1;
    }

    int completed = 0;
    int currentTime = 0;
    int lastIdx = -1; // Theo dõi tiến trình chạy ở đơn vị thời gian trước đó

    while (completed < n) {
        int idx = -1;
        int minRemaining = INT_MAX;

        // Tìm tiến trình đã đến và có remainingTime nhỏ nhất
        for (int i = 0; i < n; ++i) {
            if (processes[i].arrivalTime <= currentTime && processes[i].remainingTime > 0) {
                if (processes[i].remainingTime < minRemaining) {
                    minRemaining = processes[i].remainingTime;
                    idx = i;
                } else if (processes[i].remainingTime == minRemaining && idx != -1) {
                    // Nếu thời gian còn lại bằng nhau, ưu tiên tiến trình đến sớm hơn
                    if (processes[i].arrivalTime < processes[idx].arrivalTime) {
                        idx = i;
                    }
                }
            }
        }

        // Trường hợp CPU rỗi (chưa có tiến trình nào sẵn sàng)
        if (idx == -1) {
            int nextArrival = INT_MAX;
            for (int i = 0; i < n; ++i) {
                if (processes[i].remainingTime > 0 && processes[i].arrivalTime < nextArrival) {
                    nextArrival = processes[i].arrivalTime;
                }
            }
            if (!result.ganttChart.empty() && result.ganttChart.back().processId == "IDLE") {
                result.ganttChart.back().endTime = nextArrival;
            } else {
                result.ganttChart.push_back({"IDLE", currentTime, nextArrival});
            }
            currentTime = nextArrival;
            lastIdx = -1;
            continue;
        }

        // Ghi nhận lần đầu tiến trình được cấp CPU
        if (processes[idx].startTime == -1) {
            processes[idx].startTime = currentTime;
            processes[idx].responseTime = processes[idx].startTime - processes[idx].arrivalTime;
        }

        // Đếm số lần đổi tiến trình (context switch)
        if (lastIdx != -1 && lastIdx != idx) {
            result.contextSwitches++;
        }

        // Cập nhật biểu đồ Gantt (gộp khối liên tiếp nếu cùng tiến trình)
        if (!result.ganttChart.empty() && result.ganttChart.back().processId == processes[idx].id) {
            result.ganttChart.back().endTime = currentTime + 1;
        } else {
            result.ganttChart.push_back({processes[idx].id, currentTime, currentTime + 1});
        }

        processes[idx].remainingTime--;
        currentTime++;
        lastIdx = idx;

        // Nếu tiến trình vừa hoàn thành
        if (processes[idx].remainingTime == 0) {
            completed++;
            processes[idx].completionTime = currentTime;
            processes[idx].turnaroundTime = processes[idx].completionTime - processes[idx].arrivalTime;
            processes[idx].waitingTime = processes[idx].turnaroundTime - processes[idx].burstTime;
        }
    }

    // Tính các chỉ số trung bình
    double totalWait = 0, totalTurnaround = 0, totalResponse = 0;
    for (const auto& p : processes) {
        totalWait += p.waitingTime;
        totalTurnaround += p.turnaroundTime;
        totalResponse += p.responseTime;
    }

    result.processes = processes;
    result.avgWaitingTime = totalWait / n;
    result.avgTurnaroundTime = totalTurnaround / n;
    result.avgResponseTime = totalResponse / n;
    return result;
}
