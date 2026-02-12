grep -R "disable *= *no" /etc/xinetd.d

if your program (ex2_is_echo_sv isn't listed)
it is completely independent now
i.e disable = yes


Mode 1: Testing Standalone Mode
Start the Server
Start in standalone daemon mode
sudo ./ex2_is_echo_sv

Verify it's running
pgrep -a ex2_is_echo_sv
or
ps aux | grep ex2_is_echo_sv
or
sudo journalctl -f -t ex2_is_echo_sv  (recommended, also shows pid)


Check it's listening on port 50000
sudo netstat -tlnp | grep :50000

Test with Simple Client
RUN YOUR CLIENT(s) in another terminal
Quick test with netcat
echo "Hello Standalone Server" | nc localhost 50000

Interactive test with telnet
telnet localhost 50000

Test with Multi-Client Program
Compile the multi-client test
gcc -o ex2_is_multi_echo_client ex2_is_multi_echo_client.c
Run test with 10 clients (in another terminal) 
./multi_echo_client localhost 50000 10 3 "Hello from client %c, msg %m"
Monitor Logs
Watch syslog
sudo tail -f /var/log/syslog | grep ex2_is_echo_sv

Or with journald
sudo journalctl -f -t ex2_is_echo_sv  (recommended)


Test Graceful Shutdown
Get PID
pgrep -a ex2_is_echo_sv
or
ps aux | grep ex2_is_echo_sv

Send SIGTERM
pkill -f ex2_is_echo_sv  (recommended)
or
sudo kill -TERM $PID

verify 
pgrep -a ex2_is_echo_sv
should return nothing.

Verify graceful shutdown in logs
sudo journalctl -f -t ex2_is_echo_sv


Mode 2: Testing xinetd Mode
Install and Configure xinetd
Install xinetd
sudo apt-get install xinetd  # Ubuntu/Debian
# OR
sudo yum install xinetd      # RHEL/CentOS

Copy server to system location
sudo cp echo_server /usr/local/bin/

sudo chmod 755 /usr/local/bin/ex2_is_echo_sv

Create xinetd service file
sudo nano /etc/xinetd.d/echo
Paste This Configuration
service echo
{
        disable         = no
        type            = UNLISTED
        socket_type     = stream
        protocol        = tcp
        wait            = no
        user            = nobody
        server          = /usr/local/bin/echo_server
        server_args     = -i
        port            = 50000
        instances       = 60
        per_source      = 10
        log_on_success  += PID HOST DURATION
        log_on_failure  += HOST
}
Start xinetd
 Restart xinetd to load new config
sudo systemctl restart xinetd

find the service
ls /etc/xinetd.d/

Enable xinetd on boot
sudo systemctl enable xinetd

Verify xinetd is running
sudo systemctl status xinetd

Check if port 50000 is listening
sudo netstat -tlnp | grep :50000
Should show xinetd listening on port 50000
Test xinetd Mode
 Test single connection
echo "Hello xinetd Server" | nc localhost 50000

 Test multiple connections
for i in {1..5}; do
    (echo "Client $i via xinetd" | nc localhost 50000) &
done
wait
Monitor xinetd Logs
Watch xinetd spawn echo_server instances
sudo tail -f /var/log/syslog | grep -E 'xinetd|ex2_is_echo_sv'

 Or with journald
sudo journalctl -u xinetd -f
Verify Each Connection Gets New Process
In one terminal, monitor processes
watch -n 1 'ps aux | grep ex2_is_echo_sv'

In another terminal, make connections
while true; do
    echo "Test" | nc localhost 50000
    sleep 1
done

Direct Testing of -i Flag (Without xinetd)
You can test the -i flag directly to verify it works:
Test -i mode manually using named pipes
mkfifo /tmp/test_pipe

In terminal 1: Run server in -i mode with pipe as stdin
cat /tmp/test_pipe | ./is_echo_sv -i

In terminal 2: Send test data
echo "Testing -i mode directly" > /tmp/test_pipe

Clean up
rm /tmp/test_pipe

or run multi client
see client prog for cmd line args
e.g
./ex2_is_multi_echo_client localhost 50000 5 1 "hello"

Comparison Tests
Performance Comparison
Test Standalone Mode:
Start standalone server
sudo ./ex2_is_echo_sv

 Run performance test
time. /ex2_is_multi_echo_client localhost 50000 1 1 "Hello test"

Note the time and check logs for any issues
Test xinetd Mode:
Ensure xinetd is running with echo service configured
sudo systemctl restart xinetd

Run same performance test
time ./ex2_is_multi_echo_client localhost 50000 1 1 "Hello xinetd test"
      
Compare results

Troubleshooting  (using port 7 as demo)
Standalone Mode Issues
Problem: Server won't start
Check if port is already in use
sudo netstat -tlnp | grep :7
sudo lsof -i :7

Check syslog for errors
sudo tail -50 /var/log/syslog | grep ex2_is_echo_sv
Problem: Can't connect
Verify server is running
ps aux | grep ex2_is_echo_sv

Check firewall
sudo iptables -L -n | grep 7

Try localhost vs 127.0.0.1
nc 127.0.0.1:7
xinetd Mode Issues
Problem: xinetd won't start
Check configuration syntax
sudo xinetd -d

Check for errors
sudo systemctl status xinetd
sudo journalctl -u xinetd --no-pager
Problem: Connection refused
Verify xinetd is listening
sudo netstat -tlnp | grep :7

 Check service definition
sudo cat /etc/xinetd.d/echo

 Verify server binary exists and is executable
ls -l /usr/local/bin/echo_server
Problem: Server not being invoked
Enable debug logging in xinetd config
 Add to service definition:
   log_type = FILE /var/log/xinetd.log

 Restart xinetd
sudo systemctl restart xinetd

 Try connection and check logs
echo "test" | nc localhost 7
sudo tail -50 /var/log/xinetd.log

Security Testing
Test Connection Limits (xinetd)
Modify /etc/xinetd.d/echo to add:
 per_source = 2

 Try to open 5 connections from same IP
for i in {1..5}; do
    nc localhost 7 &
done

 Should see rejections after 2 connections
Test Maximum Children (Standalone)
 Start standalone server (MAX_CHILDREN = 100)
sudo ./echo_server

 Try to create 150 concurrent connections
./multi_echo_client localhost 7 150 10 "testing multiple connections"

Check logs - should see "Maximum children reached" messages
sudo tail -100 /var/log/syslog | grep "Maximum children"
