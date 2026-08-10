/**
 * Hospital Queue Management System - JavaScript Engine
 * Implements FIFO Queue Data Structure for Web Frontend
 */

// Custom FIFO Queue Data Structure (replicating C++ std::queue)
class FIFOQueue {
    constructor() {
        this.items = [];
    }

    // Enqueue: Add element to back of queue
    enqueue(element) {
        this.items.push(element);
    }

    // Dequeue: Remove element from front of queue
    dequeue() {
        if (this.isEmpty()) {
            return null;
        }
        return this.items.shift();
    }

    // Front: View front element without removing
    front() {
        if (this.isEmpty()) {
            return null;
        }
        return this.items[0];
    }

    isEmpty() {
        return this.items.length === 0;
    }

    size() {
        return this.items.length;
    }

    toArray() {
        return [...this.items];
    }

    removeById(id) {
        const index = this.items.findIndex(item => item.id === id);
        if (index !== -1) {
            this.items.splice(index, 1);
            return true;
        }
        return false;
    }
}

// Global Application State
const waitingQueue = new FIFOQueue();
const servedPatients = [];
const allPatientsRegistry = new Map();
let nextIdCounter = 1;

// Initialize System on DOM Load
document.addEventListener('DOMContentLoaded', () => {
    loadInitialData();
    updateDashboardUI();

    // Live wait time ticker updating every 1 second
    setInterval(() => {
        updateWaitingTimesUI();
        updateAverageWaitTimeStat();
    }, 1000);
});

// Load default seed data or load from localStorage
function loadInitialData() {
    const savedData = localStorage.getItem('hospital_queue_data');
    if (savedData) {
        try {
            const parsed = JSON.parse(savedData);
            nextIdCounter = parsed.nextIdCounter || 1;
            
            if (Array.isArray(parsed.allPatients)) {
                parsed.allPatients.forEach(p => {
                    allPatientsRegistry.set(p.id, p);
                    if (p.status === 'Waiting') {
                        waitingQueue.enqueue(p);
                    } else if (p.status === 'Served') {
                        servedPatients.push(p);
                    }
                });
            }
            return;
        } catch (e) {
            console.error('Failed to parse saved state, seeding defaults.', e);
        }
    }

    // Default Seed Data if empty
    const seedPatients = [
        { id: 'PT001', name: 'John Doe', age: 45, gender: 'Male', disease: 'Acute Appendicitis', contact: '9876543210', regTimestamp: Date.now() - 3600000, serviceTimestamp: Date.now() - 2400000, status: 'Served' },
        { id: 'PT002', name: 'Jane Smith', age: 32, gender: 'Female', disease: 'High Fever & Migraine', contact: '9876543211', regTimestamp: Date.now() - 1800000, serviceTimestamp: 0, status: 'Waiting' },
        { id: 'PT003', name: 'Robert Johnson', age: 58, gender: 'Male', disease: 'Hypertension', contact: '9876543212', regTimestamp: Date.now() - 1200000, serviceTimestamp: 0, status: 'Waiting' },
        { id: 'PT004', name: 'Emily Davis', age: 27, gender: 'Female', disease: 'Allergic Reaction', contact: '9876543213', regTimestamp: Date.now() - 600000, serviceTimestamp: 0, status: 'Waiting' }
    ];

    seedPatients.forEach(p => {
        allPatientsRegistry.set(p.id, p);
        if (p.status === 'Waiting') waitingQueue.enqueue(p);
        else if (p.status === 'Served') servedPatients.push(p);
    });

    nextIdCounter = 5;
    saveState();
}

function saveState() {
    const dataToSave = {
        nextIdCounter: nextIdCounter,
        allPatients: Array.from(allPatientsRegistry.values())
    };
    localStorage.setItem('hospital_queue_data', JSON.stringify(dataToSave));
}

// Auto ID Generator
function generateNextId() {
    const formatted = 'PT' + String(nextIdCounter).padStart(3, '0');
    return formatted;
}

// Task 1 & Task 2: Register & Enqueue Patient
function registerPatient() {
    const name = document.getElementById('patientName').value.trim();
    const age = parseInt(document.getElementById('patientAge').value);
    const gender = document.getElementById('patientGender').value;
    const disease = document.getElementById('patientDisease').value.trim();
    const contact = document.getElementById('patientContact').value.trim();

    if (!name || isNaN(age) || !gender || !disease || !contact) {
        showToast('Please fill out all required fields.', 'warning');
        return;
    }

    const patientId = generateNextId();
    nextIdCounter++;

    const newPatient = {
        id: patientId,
        name: name,
        age: age,
        gender: gender,
        disease: disease,
        contact: contact,
        regTimestamp: Date.now(),
        serviceTimestamp: 0,
        status: 'Waiting'
    };

    waitingQueue.enqueue(newPatient);
    allPatientsRegistry.set(patientId, newPatient);

    // Save & Reset Form
    saveState();
    document.getElementById('patientForm').reset();

    updateDashboardUI();
    showToast(`Patient ${name} (${patientId}) added to queue at position #${waitingQueue.size()}`, 'success');
}

// Task 3: Serve Patient (FIFO Dequeue)
function serveNextPatient() {
    if (waitingQueue.isEmpty()) {
        showToast('Waiting queue is empty! No patients to serve.', 'warning');
        return;
    }

    const patient = waitingQueue.dequeue();
    patient.status = 'Served';
    patient.serviceTimestamp = Date.now();

    allPatientsRegistry.set(patient.id, patient);
    servedPatients.unshift(patient); // add to top of served history

    saveState();
    updateDashboardUI();
    openReportModal(patient.id);
    showToast(`Now Serving: ${patient.name} (${patient.id})`, 'info');
}

// Task 4: View Next Patient
function peekNextPatient() {
    const nextP = waitingQueue.front();
    if (!nextP) {
        showToast('No patients currently in queue.', 'info');
        return;
    }

    showToast(`Next in Queue: ${nextP.name} (${nextP.id}) - Symptoms: ${nextP.disease}`, 'info');
}

// Delete Patient
function deletePatient(patientId) {
    if (!confirm(`Are you sure you want to delete patient record ${patientId}?`)) {
        return;
    }

    const p = allPatientsRegistry.get(patientId);
    if (!p) return;

    if (p.status === 'Waiting') {
        waitingQueue.removeById(patientId);
    } else if (p.status === 'Served') {
        const index = servedPatients.findIndex(sp => sp.id === patientId);
        if (index !== -1) servedPatients.splice(index, 1);
    }

    allPatientsRegistry.delete(patientId);
    saveState();
    updateDashboardUI();
    showToast(`Patient ${patientId} record deleted.`, 'success');
}

// Time Formatting Helpers
function formatWaitTime(ms) {
    if (ms < 0) ms = 0;
    const totalSecs = Math.floor(ms / 1000);
    const hours = Math.floor(totalSecs / 3600);
    const mins = Math.floor((totalSecs % 3600) / 60);
    const secs = totalSecs % 60;

    if (hours > 0) return `${hours}h ${mins}m ${secs}s`;
    if (mins > 0) return `${mins}m ${secs}s`;
    return `${secs}s`;
}

function formatTimestamp(ts) {
    if (!ts) return 'N/A';
    const date = new Date(ts);
    return date.toLocaleString();
}

// Dynamic UI Updates
function updateDashboardUI() {
    // Next ID Badge
    document.getElementById('next-id-badge').innerText = `Next ID: ${generateNextId()}`;

    // Stats Counters
    document.getElementById('stat-total').innerText = allPatientsRegistry.size;
    document.getElementById('stat-waiting').innerText = waitingQueue.size();
    document.getElementById('stat-served').innerText = servedPatients.length;

    // Render Queue Table
    renderQueueTable();
    // Render Served Table
    renderServedTable();
    // Render All Registry Table
    renderAllRegistryTable();
    // Update Dispatch Preview Card
    renderNextPatientPreview();
    // Calculate Stats
    updateAverageWaitTimeStat();
}

function renderQueueTable() {
    const tbody = document.getElementById('queueTableBody');
    tbody.innerHTML = '';

    const list = waitingQueue.toArray();
    if (list.length === 0) {
        tbody.innerHTML = `
            <tr>
                <td colspan="7" style="text-align: center; color: var(--neutral-500); padding: 2rem;">
                    <i class="fa-solid fa-clipboard-check" style="font-size: 2rem; margin-bottom: 0.5rem; color: var(--neutral-300);"></i>
                    <p>No patients currently waiting in queue</p>
                </td>
            </tr>
        `;
        return;
    }

    list.forEach((p, idx) => {
        const waitMs = Date.now() - p.regTimestamp;
        const row = document.createElement('tr');
        row.innerHTML = `
            <td><span class="pos-pill">${idx + 1}</span></td>
            <td><strong>${p.id}</strong></td>
            <td>${escapeHtml(p.name)}</td>
            <td>${escapeHtml(p.disease)}</td>
            <td>${formatTimestamp(p.regTimestamp)}</td>
            <td><span class="status-badge waiting wait-timer-cell" data-reg="${p.regTimestamp}">${formatWaitTime(waitMs)}</span></td>
            <td>
                <button class="btn btn-sm btn-outline" onclick="openReportModal('${p.id}')" title="View Report"><i class="fa-solid fa-file-lines"></i></button>
                <button class="btn btn-sm btn-outline" style="color: var(--danger-600)" onclick="deletePatient('${p.id}')" title="Delete"><i class="fa-solid fa-trash"></i></button>
            </td>
        `;
        tbody.appendChild(row);
    });
}

function renderServedTable() {
    const tbody = document.getElementById('servedTableBody');
    tbody.innerHTML = '';

    if (servedPatients.length === 0) {
        tbody.innerHTML = `<tr><td colspan="9" style="text-align: center; color: var(--neutral-500); padding: 1.5rem;">No served patient history yet.</td></tr>`;
        return;
    }

    servedPatients.forEach(p => {
        const waitMs = p.serviceTimestamp - p.regTimestamp;
        const row = document.createElement('tr');
        row.innerHTML = `
            <td><strong>${p.id}</strong></td>
            <td>${escapeHtml(p.name)}</td>
            <td>${p.age} / ${p.gender}</td>
            <td>${escapeHtml(p.disease)}</td>
            <td>${formatTimestamp(p.regTimestamp)}</td>
            <td>${formatTimestamp(p.serviceTimestamp)}</td>
            <td><strong>${formatWaitTime(waitMs)}</strong></td>
            <td><span class="status-badge served"><i class="fa-solid fa-check"></i> Served</span></td>
            <td>
                <button class="btn btn-sm btn-primary" onclick="openReportModal('${p.id}')">
                    <i class="fa-solid fa-print"></i> Report
                </button>
            </td>
        `;
        tbody.appendChild(row);
    });
}

function renderAllRegistryTable() {
    const tbody = document.getElementById('allRegistryTableBody');
    tbody.innerHTML = '';

    allPatientsRegistry.forEach(p => {
        const row = document.createElement('tr');
        row.innerHTML = `
            <td><strong>${p.id}</strong></td>
            <td>${escapeHtml(p.name)}</td>
            <td>${p.age}</td>
            <td>${p.gender}</td>
            <td>${escapeHtml(p.disease)}</td>
            <td>${p.contact}</td>
            <td>
                <span class="status-badge ${p.status.toLowerCase()}">${p.status}</span>
            </td>
            <td>
                <button class="btn btn-sm btn-outline" onclick="openReportModal('${p.id}')">Report</button>
            </td>
        `;
        tbody.appendChild(row);
    });
}

function renderNextPatientPreview() {
    const container = document.getElementById('next-patient-preview');
    const nextP = waitingQueue.front();

    if (!nextP) {
        container.innerHTML = `
            <div class="preview-placeholder">
                <i class="fa-solid fa-user-clock"></i>
                <p>No Patient In Queue</p>
            </div>
        `;
    } else {
        const waitMs = Date.now() - nextP.regTimestamp;
        container.innerHTML = `
            <div class="preview-active">
                <span class="patient-id">POSITION #1 IN QUEUE &bull; ${nextP.id}</span>
                <h4>${escapeHtml(nextP.name)} (${nextP.age} yrs)</h4>
                <p style="font-size: 0.85rem; color: var(--neutral-600); margin-top: 4px;">
                    <i class="fa-solid fa-notes-medical"></i> ${escapeHtml(nextP.disease)}
                </p>
                <p style="font-size: 0.8rem; color: var(--warning-600); font-weight: 700; margin-top: 4px;">
                    Waiting Time: ${formatWaitTime(waitMs)}
                </p>
            </div>
        `;
    }
}

function updateWaitingTimesUI() {
    const timerCells = document.querySelectorAll('.wait-timer-cell');
    const now = Date.now();
    timerCells.forEach(cell => {
        const regTs = parseInt(cell.getAttribute('data-reg'));
        if (regTs) {
            cell.innerText = formatWaitTime(now - regTs);
        }
    });
    renderNextPatientPreview();
}

function updateAverageWaitTimeStat() {
    if (servedPatients.length === 0) {
        document.getElementById('stat-avg-wait').innerText = '0s';
        return;
    }

    let totalWait = 0;
    servedPatients.forEach(p => {
        totalWait += (p.serviceTimestamp - p.regTimestamp);
    });

    const avgMs = totalWait / servedPatients.length;
    document.getElementById('stat-avg-wait').innerText = formatWaitTime(avgMs);
}

// Filter Queue Table by Search Term
function filterQueue() {
    const query = document.getElementById('searchInput').value.toLowerCase().trim();
    const rows = document.querySelectorAll('#queueTableBody tr');

    rows.forEach(row => {
        const text = row.innerText.toLowerCase();
        if (text.includes(query)) {
            row.style.display = '';
        } else {
            row.style.display = 'none';
        }
    });
}

// Tabs Switcher
function switchTab(tabId, btnElement) {
    document.querySelectorAll('.tab-content').forEach(tc => tc.style.display = 'none');
    document.querySelectorAll('.tab-btn').forEach(tb => tb.classList.remove('active'));

    document.getElementById(tabId).style.display = 'block';
    btnElement.classList.add('active');
}

// Report Card Modal Operations
function openReportModal(patientId) {
    const patient = allPatientsRegistry.get(patientId);
    if (!patient) return;

    const modalBody = document.getElementById('reportCardBody');
    const waitMs = patient.status === 'Served' 
        ? (patient.serviceTimestamp - patient.regTimestamp)
        : (Date.now() - patient.regTimestamp);

    modalBody.innerHTML = `
        <div class="report-grid">
            <div class="report-field">
                <label>Patient ID</label>
                <p>${patient.id}</p>
            </div>
            <div class="report-field">
                <label>Status</label>
                <p><span class="status-badge ${patient.status.toLowerCase()}">${patient.status}</span></p>
            </div>
            <div class="report-field">
                <label>Full Name</label>
                <p>${escapeHtml(patient.name)}</p>
            </div>
            <div class="report-field">
                <label>Age / Gender</label>
                <p>${patient.age} Years / ${patient.gender}</p>
            </div>
            <div class="report-field" style="grid-column: span 2;">
                <label>Disease / Symptoms</label>
                <p>${escapeHtml(patient.disease)}</p>
            </div>
            <div class="report-field">
                <label>Contact Number</label>
                <p>${escapeHtml(patient.contact)}</p>
            </div>
            <div class="report-field">
                <label>Registration Timestamp</label>
                <p>${formatTimestamp(patient.regTimestamp)}</p>
            </div>
            <div class="report-field">
                <label>Service Timestamp</label>
                <p>${formatTimestamp(patient.serviceTimestamp)}</p>
            </div>
            <div class="report-field">
                <label>Total Waiting Time</label>
                <p style="color: var(--primary-600);">${formatWaitTime(waitMs)}</p>
            </div>
        </div>
    `;

    document.getElementById('reportModal').classList.add('active');
}

function closeReportModal() {
    document.getElementById('reportModal').classList.remove('active');
}

// Toast Notifications
function showToast(message, type = 'info') {
    const container = document.getElementById('toastContainer');
    const toast = document.createElement('div');
    toast.className = `toast ${type}`;
    
    let icon = 'fa-info-circle';
    if (type === 'success') icon = 'fa-check-circle';
    if (type === 'warning') icon = 'fa-exclamation-triangle';

    toast.innerHTML = `<i class="fa-solid ${icon}"></i> <span>${escapeHtml(message)}</span>`;
    container.appendChild(toast);

    setTimeout(() => {
        toast.remove();
    }, 4000);
}

// XSS Sanitizer
function escapeHtml(str) {
    if (!str) return '';
    return String(str)
        .replace(/&/g, '&amp;')
        .replace(/</g, '&lt;')
        .replace(/>/g, '&gt;')
        .replace(/"/g, '&quot;')
        .replace(/'/g, '&#039;');
}
