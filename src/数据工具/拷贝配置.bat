@echo off
echo 拷贝执行文件

if not exist ..\运行\测试 md ..\运行\测试
if not exist ..\运行\测试\CenterServer md ..\运行\测试\CenterServer
if not exist ..\运行\测试\LoginServer md ..\运行\测试\LoginServer
if not exist ..\运行\测试\GameServer md ..\运行\测试\GameServer
if not exist ..\运行\测试\RobotServer md ..\运行\测试\RobotServer
if not exist ..\运行\测试\SMSServer md ..\运行\测试\SMSServer
if not exist ..\运行\测试\LoginGate md ..\运行\测试\LoginGate
if not exist ..\运行\测试\GameGate md ..\运行\测试\GameGate

copy ..\运行\Debug\CenterServer.exe ..\运行\测试\CenterServer\CenterServer.exe /y
copy ..\运行\Debug\LoginServer.exe ..\运行\测试\LoginServer\LoginServer.exe /y
copy ..\运行\Debug\GameServer.exe ..\运行\测试\GameServer\GameServer.exe /y
copy ..\运行\Debug\RobotServer.exe ..\运行\测试\RobotServer\RobotServer.exe /y
copy ..\运行\Debug\SMSServer.exe ..\运行\测试\SMSServer\SMSServer.exe /y
copy ..\运行\Debug\BaseAPI.dll ..\运行\测试\SMSServer\BaseAPI.dll /y
copy ..\运行\Debug\GateServer.exe ..\运行\测试\LoginGate\GateServer.exe /y
copy ..\运行\Debug\GateServer.exe ..\运行\测试\GameGate\GateServer.exe /y

echo 拷贝配置文件
xcopy /d /e /i /f /y .\输出配置\Configures ..\运行\测试\GameServer\Configures

pause