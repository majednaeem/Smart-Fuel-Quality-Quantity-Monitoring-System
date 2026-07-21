import 'dart:async';
import 'package:flutter/material.dart';
import 'package:flutter_bluetooth_serial/flutter_bluetooth_serial.dart';

void main() => runApp(const FuelMeterApp());

class FuelMeterApp extends StatelessWidget {
  const FuelMeterApp({super.key});

  @override
  Widget build(BuildContext context) {
    return MaterialApp(
      title: 'Fuel Meter',
      theme: ThemeData(primarySwatch: Colors.blue, useMaterial3: true),
      home: const DashboardScreen(),
    );
  }
}

class DashboardScreen extends StatefulWidget {
  const DashboardScreen({super.key});

  @override
  State<DashboardScreen> createState() => _DashboardScreenState();
}

class _DashboardScreenState extends State<DashboardScreen> {
  static const String targetDeviceName = 'FuelMeter';

  BluetoothConnection? _connection;
  bool _isConnecting = false;
  bool _isConnected = false;
  String _buffer = '';

  double volume = 0.0;
  double cost = 0.0;
  String quality = '--';

  @override
  void dispose() {
    _connection?.dispose();
    super.dispose();
  }

  Future<void> _connectToDevice() async {
    setState(() => _isConnecting = true);

    try {
      List<BluetoothDevice> bondedDevices =
          await FlutterBluetoothSerial.instance.getBondedDevices();

      final device = bondedDevices.firstWhere(
        (d) => d.name == targetDeviceName,
        orElse: () => throw Exception(
            'Pair with "$targetDeviceName" in system Bluetooth settings first.'),
      );

      final connection = await BluetoothConnection.toAddress(device.address);
      setState(() {
        _connection = connection;
        _isConnected = true;
        _isConnecting = false;
      });

      connection.input!.listen(_onDataReceived).onDone(() {
        setState(() => _isConnected = false);
      });
    } catch (e) {
      setState(() => _isConnecting = false);
      if (mounted) {
        ScaffoldMessenger.of(context)
            .showSnackBar(SnackBar(content: Text('Connection failed: $e')));
      }
    }
  }

  void _onDataReceived(List<int> data) {
    _buffer += String.fromCharCodes(data);

    while (_buffer.contains('\n')) {
      final lineEnd = _buffer.indexOf('\n');
      final line = _buffer.substring(0, lineEnd).trim();
      _buffer = _buffer.substring(lineEnd + 1);
      _parseLine(line);
    }
  }

  // Expected CSV line from the ESP32: "volume,cost,quality"
  void _parseLine(String line) {
    final parts = line.split(',');
    if (parts.length != 3) return;

    final parsedVolume = double.tryParse(parts[0]);
    final parsedCost = double.tryParse(parts[1]);
    if (parsedVolume == null || parsedCost == null) return;

    setState(() {
      volume = parsedVolume;
      cost = parsedCost;
      quality = parts[2];
    });
  }

  Color _qualityColor() {
    switch (quality) {
      case 'GOOD':
        return Colors.green;
      case 'MODERATE':
        return Colors.orange;
      case 'POOR / ADULTERATED':
        return Colors.red;
      default:
        return Colors.grey;
    }
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(title: const Text('Smart Fuel Meter')),
      body: Center(
        child: Padding(
          padding: const EdgeInsets.all(24.0),
          child: Column(
            mainAxisAlignment: MainAxisAlignment.center,
            children: [
              _buildStatCard('Volume', '${volume.toStringAsFixed(3)} L'),
              const SizedBox(height: 16),
              _buildStatCard('Cost', '${cost.toStringAsFixed(2)} BDT'),
              const SizedBox(height: 16),
              _buildStatCard('Quality', quality, color: _qualityColor()),
              const SizedBox(height: 32),
              ElevatedButton.icon(
                onPressed: _isConnecting ? null : _connectToDevice,
                icon: Icon(_isConnected ? Icons.bluetooth_connected : Icons.bluetooth),
                label: Text(_isConnecting
                    ? 'Connecting...'
                    : (_isConnected ? 'Connected' : 'Connect to FuelMeter')),
              ),
            ],
          ),
        ),
      ),
    );
  }

  Widget _buildStatCard(String label, String value, {Color? color}) {
    return Card(
      elevation: 3,
      child: Padding(
        padding: const EdgeInsets.symmetric(horizontal: 24, vertical: 16),
        child: Column(
          children: [
            Text(label, style: const TextStyle(fontSize: 16, color: Colors.grey)),
            const SizedBox(height: 4),
            Text(
              value,
              style: TextStyle(
                fontSize: 28,
                fontWeight: FontWeight.bold,
                color: color,
              ),
            ),
          ],
        ),
      ),
    );
  }
}
