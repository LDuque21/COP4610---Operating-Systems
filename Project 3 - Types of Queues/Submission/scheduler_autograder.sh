#!/bin/bash

# ===============================================================================
# CPU SCHEDULING ALGORITHMS AUTOGRADER
# ===============================================================================

echo "=========================================="
echo "  CPU Scheduling Algorithms Autograder"
echo "=========================================="
echo ""

# Initialize scores
compilation_score=0
fcfs_score=0
sjf_score=0
srt_score=0
rr_score=0
priority_score=0

# Step 1: Check required files
if [ ! -f "expected_output.txt" ]; then
    echo "❌ ERROR: expected_output.txt not found!"
    exit 1
fi

if [ ! -f "makefile" ] && [ ! -f "Makefile" ]; then
    echo "❌ ERROR: makefile not found!"
    exit 1
fi

# Step 2: Clean rebuild
echo "🔨 Building scheduler..."
if timeout 5 make rebuild >/dev/null 2>&1; then
    compilation_score=10
    echo "✅ Compilation successful"
else
    echo "❌ Compilation failed"
    exit 1
fi

# Step 3: Generate student output
echo "🚀 Running scheduler..."
if timeout 5 ./scheduler > student_output.txt 2>&1; then
    echo "✅ Scheduler executed"
else
    echo "❌ Scheduler execution failed or timed out"
    exit 1
fi

echo ""

# Extract algorithm data function
extract_algorithm_data() {
    local algorithm=$1
    local file=$2

    awk -v alg="$algorithm" '
    BEGIN { found=0; in_section=0 }
    $0 == alg { found=1; in_section=1; next }
    found && in_section && /^[A-Z][A-Z_]*$/ && $0 != alg { in_section=0; exit }
    found && in_section && /^[[:space:]]*$/ { next }
    found && in_section && /^[[:space:]]*[0-9]+[[:space:]]+[0-9]+[[:space:]]+[0-9]+/ {
        gsub(/^[[:space:]]+|[[:space:]]+$/, "")
        print "PROC:" $1 "," $2 "," $3
    }
    found && in_section && /^AWT:/ {
        match($0, /[0-9]+\.?[0-9]*/)
        if (RSTART > 0) print "AVGW:" substr($0, RSTART, RLENGTH)
    }
    found && in_section && /^ATT:/ {
        match($0, /[0-9]+\.?[0-9]*/)
        if (RSTART > 0) print "AVGT:" substr($0, RSTART, RLENGTH)
    }
    ' "$file"
}

# Compare algorithm data function
compare_algorithm_data() {
    local student_data="$1"
    local expected_data="$2"

    if [[ -z "$expected_data" || -z "$student_data" ]]; then
        echo "0"
        return
    fi

    local exp_procs=$(echo "$expected_data" | grep "^PROC:")
    local stu_procs=$(echo "$student_data" | grep "^PROC:")
    local exp_avgw=$(echo "$expected_data" | grep "^AVGW:" | cut -d: -f2)
    local stu_avgw=$(echo "$student_data" | grep "^AVGW:" | cut -d: -f2)
    local exp_avgt=$(echo "$expected_data" | grep "^AVGT:" | cut -d: -f2)
    local stu_avgt=$(echo "$student_data" | grep "^AVGT:" | cut -d: -f2)

    local proc_count=$(echo "$exp_procs" | grep -c "^PROC:" 2>/dev/null || echo "0")
    local avg_count=0
    
    if [[ -n "$exp_avgw" ]]; then avg_count=$((avg_count + 1)); fi
    if [[ -n "$exp_avgt" ]]; then avg_count=$((avg_count + 1)); fi
    
    local total_items=$((proc_count + avg_count))
    
    if [[ $total_items -eq 0 ]]; then
        echo "0"
        return
    fi

    local correct_items=0

    # Check process data
    if [[ -n "$exp_procs" ]]; then
        while IFS= read -r exp_line; do
            if [[ -n "$exp_line" ]] && echo "$stu_procs" | grep -Fxq "$exp_line"; then
                correct_items=$((correct_items + 1))
            fi
        done <<< "$exp_procs"
    fi

    # Check averages with tolerance
    if [[ -n "$exp_avgw" && -n "$stu_avgw" ]]; then
        local avgw_match=$(awk -v ref="$exp_avgw" -v stu="$stu_avgw" \
            'BEGIN { print (sqrt((ref-stu)^2) <= 0.01) }')
        if [[ "$avgw_match" = "1" ]]; then
            correct_items=$((correct_items + 1))
        fi
    fi

    if [[ -n "$exp_avgt" && -n "$stu_avgt" ]]; then
        local avgt_match=$(awk -v ref="$exp_avgt" -v stu="$stu_avgt" \
            'BEGIN { print (sqrt((ref-stu)^2) <= 0.01) }')
        if [[ "$avgt_match" = "1" ]]; then
            correct_items=$((correct_items + 1))
        fi
    fi

    local percentage=$(( (correct_items * 100) / total_items ))
    echo "$percentage"
}

# Step 4: Compare and grade algorithms
algorithms=("FCFS:15" "SJF:15" "SRT:20" "RR:15" "PRIORITY_NP:15")

echo "🔍 Grading Algorithms..."
echo ""

for algo_info in "${algorithms[@]}"; do
    algorithm=$(echo "$algo_info" | cut -d':' -f1)
    max_points=$(echo "$algo_info" | cut -d':' -f2)

    echo "   Testing $algorithm..."

    student_data=$(extract_algorithm_data "$algorithm" "student_output.txt")
    expected_data=$(extract_algorithm_data "$algorithm" "expected_output.txt")

    if [[ -n "$expected_data" && -n "$student_data" ]]; then
        match_percentage=$(compare_algorithm_data "$student_data" "$expected_data")
        points=$(( (max_points * match_percentage) / 100 ))
    else
        match_percentage=0
        points=0
    fi

    # Show results
    if [[ $match_percentage -eq 100 ]]; then
        echo "   ✅ $algorithm: Perfect match ($points/$max_points points)"
    else
        echo "   ❌ $algorithm: $match_percentage% match ($points/$max_points points)"
        echo "   Expected Output: (PID, Waiting_Time, Turnaround_Time)"
        echo "$expected_data" | sed 's/^/      /'
        echo "   Your Output: (PID, Waiting_Time, Turnaround_Time)"
        echo "$student_data" | sed 's/^/      /'
    fi

    case $algorithm in
        "FCFS") fcfs_score=$points ;;
        "SJF") sjf_score=$points ;;
        "SRT") srt_score=$points ;;
        "RR") rr_score=$points ;;
        "PRIORITY_NP") priority_score=$points ;;
    esac
    echo ""
done

# Step 5: Final results
total_score=$((compilation_score + fcfs_score + sjf_score + srt_score + rr_score + priority_score))

echo "=========================================="
echo "      FINAL RESULTS"
echo "=========================================="
echo "Compilation:            $compilation_score/10"
echo "FCFS Implementation:    $fcfs_score/15"
echo "SJF Implementation:     $sjf_score/15"
echo "SRT Implementation:     $srt_score/20"
echo "Round Robin:            $rr_score/15"
echo "Priority Scheduling:    $priority_score/15"
echo "----------------------------------------"
echo "TOTAL SCORE:            $total_score/90"
echo "PERCENTAGE:             $(( (total_score * 100) / 90 ))%"
echo "=========================================="

echo ""

if [[ $total_score -eq 90 ]]; then
    echo "🎉 PERFECT! All algorithms working correctly!"
elif [[ $total_score -ge 75 ]]; then
    echo "🌟 EXCELLENT! Strong implementation!"
elif [[ $total_score -ge 50 ]]; then
    echo "👍 GOOD! Most algorithms working!"
else
    echo "❌ NEEDS WORK!"
fi

echo ""
exit 0