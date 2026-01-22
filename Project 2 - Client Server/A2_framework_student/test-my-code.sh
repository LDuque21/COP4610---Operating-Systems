#!/bin/bash
echo
echo "      🎓 COP4610 Programming Assignment 2 - TCP Sockets, Threads, Processes, Signals"
echo "                         ... Autograding Your Implementation ...                     "
echo "                         📅 Date: $(date)                                           "
echo "      ⏱️  ...This should take about 30-45 seconds (we're being patient!)...      "
echo
 
# Check if source files exist
if [ ! -f "server.c" ] || [ ! -f "client.c" ]; then
    echo "❌ Source files not found. Make sure server.c and client.c are in this directory."
    echo "💡 Tip: Rename your skeleton files to server.c and client.c for testing!"
    exit 1
fi

# Create a temporary test script to avoid quote escaping issues
cat > docker_test_script.sh << 'SCRIPT_EOF'
#!/bin/bash

# Clean up any previous test files
rm -f *.log server client 2>/dev/null

# Initialize score tracking
TOTAL_SCORE=0
MAX_SCORE=90
    
echo "📚 =========================== TEST 1: COMPILATION (10 points) ==============================="
echo "Testing client-server compilation..."
echo

# Test both compilations with more time and better feedback
gcc server.c -o server -lpthread -Wall -Wextra 2>server_compile.log &
SERVER_COMPILE_PID=$!
gcc client.c -o client -lpthread -Wall -Wextra 2>client_compile.log &
CLIENT_COMPILE_PID=$!

# Wait for both compilations
wait $SERVER_COMPILE_PID
SERVER_COMPILE_RESULT=$?
wait $CLIENT_COMPILE_PID  
CLIENT_COMPILE_RESULT=$?

if [ $SERVER_COMPILE_RESULT -eq 0 ]; then
    echo "✅ Server compilation: 5/5 points"
    SERVER_COMPILE=5
else
    echo "⚠️  Server compilation: 0/5 points"
    echo "🔧 Compilation errors in server.c:"
    cat server_compile.log | head -3
    SERVER_COMPILE=0
fi

if [ $CLIENT_COMPILE_RESULT -eq 0 ]; then
    echo "✅ Client compilation: 5/5 points"
    CLIENT_COMPILE=5
else
    echo "⚠️  Client compilation: 0/5 points"
    echo "🔧 Compilation errors in client.c:"
    cat client_compile.log | head -3
    CLIENT_COMPILE=0
fi

COMPILATION_SCORE=$((SERVER_COMPILE + CLIENT_COMPILE))
TOTAL_SCORE=$((TOTAL_SCORE + COMPILATION_SCORE))

echo
echo "📊 Compilation Score: $COMPILATION_SCORE/10"
[ $COMPILATION_SCORE -eq 10 ] && echo "🎉 Perfect compilation! You are off to a great start!"
[ $COMPILATION_SCORE -eq 5 ] && echo "👍 Half way there! Fix the remaining compilation errors."
[ $COMPILATION_SCORE -eq 0 ] && echo "🔧 Do not worry - compilation errors are part of learning!"
echo

# Only continue if at least one file compiles
if [ $COMPILATION_SCORE -eq 0 ]; then
    echo "🚧 Cannot run tests - let us fix compilation first!"
    echo "📖 Check the TODO comments in your skeleton files for guidance."
    echo "⭐ Current Progress: $TOTAL_SCORE/$MAX_SCORE points"
    exit 1
fi
     
echo "🏗️ ======================== TEST 2: BASIC FUNCTIONALITY (25 points) =========================="
echo "Testing core client-server communication..."
echo

# Test server startup with more patience
timeout 12 ./server > server.log 2>&1 &
SERVER_PID=$!
echo "⏳ Starting server (being patient)..."
sleep 2  # More generous startup time

BASIC_SCORE=0

if kill -0 $SERVER_PID 2>/dev/null; then
    echo "✅ Server startup: 5/5 points - Server is running!"
    BASIC_SCORE=5
else
    echo "⚠️  Server startup: 0/5 points"
    echo "🔧 Server failed to start. Common issues:"
    echo "   • Check if port 8080 is already in use"
    echo "   • Verify socket creation and binding code"
    echo "   • Look at server.log for error messages"
    head -3 server.log 2>/dev/null
    BASIC_SCORE=0
fi

# Test basic client connection with patience
if [ $BASIC_SCORE -eq 5 ]; then
    echo "⏳ Testing client connection..."
    echo 'EXIT' | timeout 10 ./client > client.log 2>&1
    CLIENT_RESULT=$?
    
    if [ $CLIENT_RESULT -eq 0 ]; then
        echo "✅ Client connection: 8/8 points - Perfect connection!"
        BASIC_SCORE=$((BASIC_SCORE + 8))
    elif grep -q -i 'connect' client.log; then
        echo "👍 Client connection: 4/8 points - Partial connection detected!"
        echo "💡 Tip: Check client TODO 1 (connect_to_server function)"
        BASIC_SCORE=$((BASIC_SCORE + 4))
    else
        echo "⚠️  Client connection: 0/8 points"
        echo "🔧 Client failed to connect. Check:"
        echo "   • Server must be running first"
        echo "   • Client connect_to_server function"
        echo "   • IP address and port configuration"
    fi
fi

# Test command execution with generous timeout
if [ $BASIC_SCORE -ge 9 ]; then
    echo "⏳ Testing command execution..."
    echo -e 'echo "Hello World"\nEXIT' | timeout 10 ./client > command_test.log 2>&1
    
    if grep -q 'Hello World' command_test.log; then
        echo "✅ Command execution: 10/10 points - Commands working perfectly!"
        BASIC_SCORE=$((BASIC_SCORE + 10))
    elif grep -q -i 'hello\|world' command_test.log; then
        echo "👍 Command execution: 6/10 points - Partial command output detected!"
        echo "💡 Tip: Check server TODO 3 (execute_shell_command)"
        BASIC_SCORE=$((BASIC_SCORE + 6))
    elif [ -s command_test.log ]; then
        echo "🔧 Command execution: 3/10 points - Server responding but command issues"
        echo "💡 Tip: Verify fork() and execlp() implementation"
        BASIC_SCORE=$((BASIC_SCORE + 3))
    else
        echo "⚠️  Command execution: 0/10 points"
        echo "🔧 No command output detected. Check TODO 3 and 4 in server."
    fi
fi

# Test HELP command gently
if [ $BASIC_SCORE -ge 13 ]; then
    echo "⏳ Testing HELP command..."
    echo -e 'HELP\nEXIT' | timeout 8 ./client > help_test.log 2>&1
    
    if grep -q -i 'help\|command\|available' help_test.log; then
        echo "✅ HELP command: 2/2 points - Great user experience!"
        BASIC_SCORE=$((BASIC_SCORE + 2))
    else
        echo "👍 HELP command: 1/2 points - Basic functionality works!"
        echo "💡 Tip: Enhance HELP response in handle_user_command"
        BASIC_SCORE=$((BASIC_SCORE + 1))
    fi
fi

# Clean up server gently
kill $SERVER_PID 2>/dev/null
sleep 1
kill -9 $SERVER_PID 2>/dev/null  # Force kill if needed
wait $SERVER_PID 2>/dev/null

TOTAL_SCORE=$((TOTAL_SCORE + BASIC_SCORE))
echo
echo "📊 Basic Functionality Score: $BASIC_SCORE/25"
[ $BASIC_SCORE -ge 20 ] && echo "🎉 Excellent basic functionality!"
[ $BASIC_SCORE -ge 10 ] && [ $BASIC_SCORE -lt 20 ] && echo "👍 Good progress on basic features!"
[ $BASIC_SCORE -lt 10 ] && echo "🔧 Keep working on the core functionality - you are learning!"
echo
  
echo "🧵 =========================== TEST 3: THREADING (25 points) ================================="
echo "Testing if your server can handle multiple clients..."
echo

# Test concurrent clients with more patience
timeout 20 ./server > server_thread.log 2>&1 &
SERVER_PID=$!
sleep 3  # More generous startup time

THREADING_SCORE=0

if kill -0 $SERVER_PID 2>/dev/null; then
    echo "⏳ Testing 3 clients simultaneously (this takes a moment)..."
    
    # Start 3 clients with generous timeouts and better spacing
    echo 'ls' | timeout 12 ./client > client1.log 2>&1 &
    CLIENT1_PID=$!
    sleep 1  # Increased delay
    echo 'pwd' | timeout 12 ./client > client2.log 2>&1 &
    CLIENT2_PID=$!
    sleep 1  # Increased delay
    echo 'date' | timeout 12 ./client > client3.log 2>&1 &
    CLIENT3_PID=$!
    
    # Wait for all clients patiently
    wait $CLIENT1_PID
    wait $CLIENT2_PID  
    wait $CLIENT3_PID
    
    # Check success with more lenient criteria
    SUCCESS_COUNT=0
    if [ -s client1.log ] && ! grep -q -i 'connection.*refused\|connection.*failed\|cannot.*connect' client1.log; then
        SUCCESS_COUNT=$((SUCCESS_COUNT + 1))
    fi
    if [ -s client2.log ] && ! grep -q -i 'connection.*refused\|connection.*failed\|cannot.*connect' client2.log; then
        SUCCESS_COUNT=$((SUCCESS_COUNT + 1))
    fi
    if [ -s client3.log ] && ! grep -q -i 'connection.*refused\|connection.*failed\|cannot.*connect' client3.log; then
        SUCCESS_COUNT=$((SUCCESS_COUNT + 1))
    fi
    
    if [ $SUCCESS_COUNT -eq 3 ]; then
        echo "✅ Multiple clients: 25/25 points - Perfect threading!"
        THREADING_SCORE=25
    elif [ $SUCCESS_COUNT -eq 2 ]; then
        echo "🎉 Multiple clients: 23/25 points - Great! 2/3 clients worked!"
        THREADING_SCORE=23
    elif [ $SUCCESS_COUNT -eq 1 ]; then
        echo "👍 Multiple clients: 18/25 points - Good start! 1/3 clients worked!"
        THREADING_SCORE=18
    else
        # Check if server at least accepts connections
        if grep -q -i 'connected\|accept' server_thread.log; then
            echo "🔧 Multiple clients: 12/25 points - Server accepts connections!"
            THREADING_SCORE=12
        else
            echo "⚠️  Multiple clients: 5/25 points - Server running but connection issues"
            THREADING_SCORE=5
        fi
    fi
else
    echo "⚠️  Multiple clients: 0/25 points (server not running)"
    echo "🔧 Server crashed. Check basic functionality first."
    THREADING_SCORE=0
fi

kill $SERVER_PID 2>/dev/null
wait $SERVER_PID 2>/dev/null

TOTAL_SCORE=$((TOTAL_SCORE + THREADING_SCORE))
echo
echo "📊 Threading Score: $THREADING_SCORE/25"
[ $THREADING_SCORE -ge 20 ] && echo "🏆 Excellent threading implementation!"
[ $THREADING_SCORE -ge 10 ] && [ $THREADING_SCORE -lt 20 ] && echo "👍 Good threading progress!"
[ $THREADING_SCORE -lt 10 ] && echo "🔧 Threading is tricky - keep practicing!"
echo
    
echo "⏰ ======================== TEST 4: TIMEOUT HANDLING (10 points) ============================="
echo "Testing if commands timeout after 3 seconds..."
echo

# Test command timeout with generous margins
timeout 15 ./server > server_timeout.log 2>&1 &
SERVER_PID=$!
sleep 2

TIMEOUT_SCORE=0

if kill -0 $SERVER_PID 2>/dev/null; then
    echo "⏳ Testing sleep command (should timeout)..."
    start_time=$(date +%s)
    echo 'sleep 5' | timeout 12 ./client > timeout_test.log 2>&1
    end_time=$(date +%s)
    duration=$((end_time - start_time))
    
    if [ $duration -le 5 ] && (grep -q -i 'timeout' timeout_test.log || [ $duration -le 4 ]); then
        echo "✅ Command timeout: 10/10 points - Perfect timeout handling!"
        TIMEOUT_SCORE=10
    elif [ $duration -le 6 ]; then
        echo "🎉 Command timeout: 8/10 points - Very close! Timing is almost perfect!"
        echo "💡 Tip: Fine-tune the 3-second timeout in execute_shell_command"
        TIMEOUT_SCORE=8
    elif [ $duration -le 8 ]; then
        echo "👍 Command timeout: 5/10 points - Timeout works but needs adjustment!"
        echo "💡 Tip: Check COMMAND_TIMEOUT constant and kill() usage"
        TIMEOUT_SCORE=5
    else
        echo "🔧 Command timeout: 2/10 points - Commands run but no timeout detected"
        echo "💡 Tip: Implement timeout logic in TODO 3 (execute_shell_command)"
        TIMEOUT_SCORE=2
    fi
else
    echo "⚠️  Command timeout: 0/10 points (server not running)"
    TIMEOUT_SCORE=0
fi

kill $SERVER_PID 2>/dev/null
wait $SERVER_PID 2>/dev/null

TOTAL_SCORE=$((TOTAL_SCORE + TIMEOUT_SCORE))
echo
echo "📊 Timeout Score: $TIMEOUT_SCORE/10"
[ $TIMEOUT_SCORE -ge 8 ] && echo "🏆 Great timeout implementation!"
[ $TIMEOUT_SCORE -ge 5 ] && [ $TIMEOUT_SCORE -lt 8 ] && echo "👍 Timeout partially working!"
[ $TIMEOUT_SCORE -lt 5 ] && echo "🔧 Timeouts need work - check TODO 3!"
echo

echo "🛡️ =========================== TEST 5: SIGNAL HANDLING (10 points) ==========================="
echo "Testing Ctrl+C (SIGINT) graceful shutdown..."
echo

SIGNAL_SCORE=0

# Test server graceful shutdown with very generous timing
timeout 20 ./server > server_signal.log 2>&1 &
SERVER_PID=$!
sleep 3  # Extra startup time

if kill -0 $SERVER_PID 2>/dev/null; then
    echo "⏳ Testing graceful shutdown with SIGINT..."
    
    # Send SIGINT to server (Ctrl+C simulation)
    kill -INT $SERVER_PID 2>/dev/null
    
    # Give server generous time to clean up
    CLEANUP_TIMEOUT=5
    CLEANUP_COUNT=0
    SERVER_SHUTDOWN=0
    
    while [ $CLEANUP_COUNT -lt $CLEANUP_TIMEOUT ]; do
        if ! kill -0 $SERVER_PID 2>/dev/null; then
            SERVER_SHUTDOWN=1
            break
        fi
        sleep 1
        CLEANUP_COUNT=$((CLEANUP_COUNT + 1))
    done
    
    if [ $SERVER_SHUTDOWN -eq 1 ]; then
        echo "✅ Graceful shutdown: 6/6 points - Server responds to Ctrl+C!"
        SIGNAL_SCORE=6
        
        # Check for cleanup messages (generous criteria)
        if grep -q -i 'shutdown\|cleanup\|graceful\|signal\|shutting' server_signal.log; then
            echo "✅ Cleanup messages: 3/3 points - Great user feedback!"
            SIGNAL_SCORE=$((SIGNAL_SCORE + 3))
        else
            echo "👍 Cleanup messages: 2/3 points - Shutdown works!"
            echo "💡 Tip: Add informative shutdown messages"
            SIGNAL_SCORE=$((SIGNAL_SCORE + 2))
        fi
        
        # Test server restart capability (generous)
        echo "⏳ Testing if server can restart cleanly..."
        timeout 8 ./server > server_restart_test.log 2>&1 &
        RESTART_PID=$!
        sleep 2
        
        if kill -0 $RESTART_PID 2>/dev/null; then
            echo "✅ Resource cleanup: 1/1 points - Perfect cleanup!"
            SIGNAL_SCORE=$((SIGNAL_SCORE + 1))
            kill $RESTART_PID 2>/dev/null
            wait $RESTART_PID 2>/dev/null
        else
            if grep -q -i 'address.*already.*in.*use' server_restart_test.log; then
                echo "🔧 Resource cleanup: 0/1 points - Socket not fully cleaned"
                echo "💡 Tip: Use SO_REUSEADDR and close() in cleanup"
            else
                echo "👍 Resource cleanup: 1/1 points - Restart issue unrelated to cleanup"
                SIGNAL_SCORE=$((SIGNAL_SCORE + 1))
            fi
        fi
    else
        echo "🔧 Graceful shutdown: 3/6 points - Server running but no SIGINT response"
        echo "💡 Tip: Implement signal handler in TODO 6 (cleanup_and_exit)"
        SIGNAL_SCORE=3
        # Force kill the server
        kill -KILL $SERVER_PID 2>/dev/null
        wait $SERVER_PID 2>/dev/null
    fi
else
    echo "⚠️  Signal handling: 0/10 points (server not running)"
fi

TOTAL_SCORE=$((TOTAL_SCORE + SIGNAL_SCORE))
echo
echo "📊 Signal Handling Score: $SIGNAL_SCORE/10"
[ $SIGNAL_SCORE -ge 8 ] && echo "🏆 Excellent signal handling!"
[ $SIGNAL_SCORE -ge 5 ] && [ $SIGNAL_SCORE -lt 8 ] && echo "👍 Good signal handling progress!"
[ $SIGNAL_SCORE -lt 5 ] && echo "🔧 Signal handling needs work - check TODO 6!"
echo

echo "🛠️ ========================== TEST 6: ERROR HANDLING (10 points) ============================="
echo "Testing how well your server handles errors and edge cases..."
echo

ERROR_SCORE=0

# Test invalid command handling gently
timeout 12 ./server > server_error.log 2>&1 &
SERVER_PID=$!
sleep 2

if kill -0 $SERVER_PID 2>/dev/null; then
    echo "⏳ Testing invalid command handling..."
    echo -e 'invalidcommand123\nEXIT' | timeout 8 ./client > error_test.log 2>&1
    
    if grep -q -i 'command not found\|not found\|error' error_test.log; then
        echo "✅ Invalid command handling: 10/10 points - Perfect error handling!"
        ERROR_SCORE=10
    elif [ -s error_test.log ]; then
        echo "👍 Invalid command handling: 7/10 points - Server responds to invalid commands!"
        ERROR_SCORE=7
    else
        echo "🔧 Invalid command handling: 3/10 points - Server running but response issues"
        ERROR_SCORE=3
    fi
else
    echo "⚠️  Invalid command handling: 0/10 points (server not running)"
fi

kill $SERVER_PID 2>/dev/null
wait $SERVER_PID 2>/dev/null

TOTAL_SCORE=$((TOTAL_SCORE + ERROR_SCORE))
echo
echo "📊 Error Handling Score: $ERROR_SCORE/10"
[ $ERROR_SCORE -ge 8 ] && echo "🏆 Excellent error handling!"
[ $ERROR_SCORE -ge 5 ] && [ $ERROR_SCORE -lt 8 ] && echo "👍 Good error handling!"
[ $ERROR_SCORE -lt 5 ] && echo "🔧 Error handling needs improvement!"
echo

# Final results  
echo   
echo "##############################################################################################"
echo "                                    FINAL RESULTS"
echo "##############################################################################################"
echo "🏆 TOTAL SCORE: $TOTAL_SCORE/$MAX_SCORE points"
echo "📊 MANUAL GRADING: Code Quality (10 points) - graded by instructor"
echo "📊 TOTAL POSSIBLE: 100 points"

PERCENTAGE=$((TOTAL_SCORE * 100 / MAX_SCORE))
echo "📊 AUTOMATED PERCENTAGE: $PERCENTAGE%"
echo

if [ $PERCENTAGE -ge 90 ]; then
    echo "🏆🎉 OUTSTANDING WORK! 🎉🏆"
    echo "Your implementation is excellent and ready for submission!"    
elif [ $PERCENTAGE -ge 80 ]; then
    echo "🎉✨ EXCELLENT PROGRESS! ✨🎉"
    echo "You are doing great! Just a few tweaks and you will have it perfect!"    
elif [ $PERCENTAGE -ge 70 ]; then
    echo "👍🌟 GREAT JOB! 🌟👍"
    echo "You are well on your way! Keep building on this solid foundation!"    
elif [ $PERCENTAGE -ge 60 ]; then
    echo "💪🚀 GOOD PROGRESS! 🚀💪"
    echo "You are learning and improving! Focus on the core functionality first."    
elif [ $PERCENTAGE -ge 40 ]; then
    echo "🔧📚 KEEP LEARNING! 📚🔧"
    echo "You are building important skills! Focus on compilation and basic functionality."
    echo "Programming is a journey - you are making progress!"
else
    echo "🌱🎯 JUST GETTING STARTED! 🎯🌱"
    echo "Everyone starts somewhere! Focus on getting the code to compile first."
    echo "Check the TODO comments - they are your roadmap to success!"
fi

echo
echo "📈 Score Breakdown:"
echo "   📚 Compilation: $COMPILATION_SCORE/10"
echo "   🏗️  Basic Functionality: $BASIC_SCORE/25"
echo "   🧵 Threading: $THREADING_SCORE/25"
echo "   ⏰ Timeout Handling: $TIMEOUT_SCORE/10"
echo "   🛡️  Signal Handling: $SIGNAL_SCORE/10"
echo "   🛠️  Error Handling: $ERROR_SCORE/10"
echo "   💻 Code Quality: 10 points (manual grading by instructor)"
echo

if [ $TOTAL_SCORE -lt $MAX_SCORE ]; then
    echo
    echo "🚀 Next Steps to Improve:"
    [ $COMPILATION_SCORE -lt 10 ] && echo "   1️⃣  Fix compilation errors first"
    [ $BASIC_SCORE -lt 25 ] && echo "   2️⃣  Focus on basic client-server communication"
    [ $THREADING_SCORE -lt 25 ] && echo "   3️⃣  Work on threading implementation"
    [ $TIMEOUT_SCORE -lt 10 ] && echo "   4️⃣  Implement command timeout handling"
    [ $SIGNAL_SCORE -lt 10 ] && echo "   5️⃣  Add graceful shutdown with signal handling"
    [ $ERROR_SCORE -lt 10 ] && echo "   6️⃣  Improve error handling"
fi

echo
echo "Testing completed!"
echo
SCRIPT_EOF

# Run the test script in Docker
bash docker_test_script.sh

# Clean up the temporary script
rm -f docker_test_script.sh