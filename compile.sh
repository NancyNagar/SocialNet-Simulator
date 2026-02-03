rm -f SocialNet.out

g++ -O2 -Wall main.cpp -o SocialNet.out
if [ $? -eq 0 ]; then
    ./SocialNet.out < test_commands.txt
fi