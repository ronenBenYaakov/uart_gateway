# 🧠 Embedded Software + Hardware Metadata Registry System

## 📌 Overview

This project is an embedded **device & firmware metadata registry system** built on **ESP32 (ESP-IDF)**.
It is NOT just a UART handler — it is a **lightweight edge database for tracking devices, hardware, and software state**.

---

## 🎯 What This System Does

This firmware acts as a small **IoT fleet registry running on the device itself**.

It tracks:

* 🖥️ Hardware identity (model, revision)
* 💾 Firmware version
* 🧱 Build / software metadata
* ⏱️ Last seen timestamps
* 📦 Packet activity
* ❌ Error counts
* 🟢 / 🔴 Online & offline state

---

## 🏗️ System Architecture

```
📡 UART / HTTP Input
        ↓
🧩 Parser (command decoding)
        ↓
🔀 Router (command dispatcher)
        ↓
🗄️ Device Registry (in-memory DB)
        ↓
📊 Monitor (health + analytics)
        ↓
🌐 Optional WiFi / HTTP API layer
```

---

## 🧬 Core Idea

Instead of just receiving commands, the system stores **structured device intelligence**.

Each device becomes a **software + hardware record**, not just an ID.

---

## 📦 Device Model

Each registered device contains:

* 🆔 Device ID
* 🧩 Hardware version
* 🏷️ Hardware model
* 💿 Firmware version
* 🔖 Build ID
* ⏱️ Last seen time
* 📊 Packet counter
* ⚠️ Error counter
* 🟢 Offline/online status

---

## 📡 Command Interface

### 🔧 Current UART Commands

```
DB.REGISTER 1 hw=2 model=esp32 fw=1.0.0 build=abc123
DB.UPDATE 1 fw=1.0.1
DB.GET 1
DB.LIST
```

---

### 🚀 What This Enables

You can now:

* 📥 Register device metadata
* 🔄 Update firmware versions live
* 🔍 Query device state
* 📋 List full fleet status

---

## 📊 Monitoring System

The system continuously analyzes device health:

* 🟢 Detects active devices
* 🔴 Flags offline devices (timeout-based)
* 📈 Tracks activity levels
* 🧮 Reports system-wide statistics

### Example Output

```
=== DEVICE STATUS ===
🖥️ Device 1 | hw=2 esp32 | fw=1.0.0 | build=abc123 | packets=120 | errors=0 🟢
🖥️ Device 2 | hw=1 esp32 | fw=0.9.5 | build=xyz999 | packets=45  | errors=2 🔴
```

---

## 🔐 Key Capabilities

### 💾 Firmware Tracking

* Version monitoring
* Build identification
* Deployment visibility

### 🖥️ Hardware Registry

* Device classification
* Hardware revision tracking
* Fleet segmentation

### 📊 Observability

* Packet statistics
* Error tracking
* Device uptime estimation
* Health monitoring

---

## 🚀 Build & Run

### ⚙️ Setup ESP-IDF

```bash
. $HOME/esp/esp-idf/export.sh
```

---

### 🛠️ Configure

```bash
idf.py set-target esp32
idf.py menuconfig
```

---

### 🧱 Build

```bash
idf.py build
```

---

### 📡 Flash

```bash
idf.py flash
```

---

### 📟 Monitor

```bash
idf.py monitor
```

---

## 🔄 Roadmap

### 🟢 Phase 1 (Current)

* UART ingestion
* Device registry (in-memory DB)
* Monitoring system

---

### 🟡 Phase 2

* 🌐 HTTP + JSON API
* 📡 Remote device queries

---

### 🔵 Phase 3

* 💾 Persistent storage (flash / NVS)
* 🔁 Crash recovery

---

### 🔴 Phase 4

* 🚀 OTA firmware tracking
* 📊 Web dashboard
* 🌍 Fleet management system

---

## 🧠 System Philosophy

This project is built as a **low-level embedded registry core**, designed to evolve into:

* 🛰️ IoT fleet management system
* 🏭 Industrial device monitoring layer
* 📦 Firmware + hardware inventory tracker
* ⚙️ Edge database engine