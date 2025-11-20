// Konfigurasi Thingspeak - GANTI DENGAN DATA ANDA
const THINGSPEAK_CHANNEL_ID = '3153051';
const THINGSPEAK_READ_API_KEY = 'JNYLUK6GD6C82H7T';
const UPDATE_INTERVAL = 10000; // 10 detik

// Elemen DOM
const temperatureValue = document.getElementById('temperatureValue');
const lastUpdate = document.getElementById('lastUpdate');
const statusElement = document.getElementById('status');
const connectionStatus = document.getElementById('connectionStatus');
const refreshBtn = document.getElementById('refreshBtn');
const updateInterval = document.getElementById('updateInterval');

// Chart.js setup
const ctx = document.getElementById('temperatureChart').getContext('2d');
const temperatureChart = new Chart(ctx, {
    type: 'line',
    data: {
        labels: [],
        datasets: [{
            label: 'Suhu (°C)',
            data: [],
            borderColor: '#667eea',
            backgroundColor: 'rgba(102, 126, 234, 0.1)',
            borderWidth: 2,
            fill: true,
            tension: 0.4
        }]
    },
    options: {
        responsive: true,
        scales: {
            y: {
                beginAtZero: false,
                title: {
                    display: true,
                    text: 'Suhu (°C)'
                }
            },
            x: {
                title: {
                    display: true,
                    text: 'Waktu'
                }
            }
        }
    }
});

// Fungsi untuk mengambil data dari Thingspeak
async function fetchTemperatureData() {
    try {
        statusElement.textContent = '🔄 Mengambil data...';
        statusElement.className = 'status normal';
        
        const url = `https://api.thingspeak.com/channels/${THINGSPEAK_CHANNEL_ID}/feeds.json?api_key=${THINGSPEAK_READ_API_KEY}&results=10`;
        
        const response = await fetch(url);
        
        if (!response.ok) {
            throw new Error(`HTTP error! status: ${response.status}`);
        }
        
        const data = await response.json();
        
        if (data.feeds && data.feeds.length > 0) {
            updateDisplay(data);
            updateConnectionStatus(true);
        } else {
            throw new Error('No data available');
        }
        
    } catch (error) {
        console.error('Error fetching data:', error);
        updateConnectionStatus(false);
        statusElement.textContent = '❌ Error: Gagal mengambil data';
        statusElement.className = 'status danger';
        temperatureValue.textContent = '--';
        lastUpdate.textContent = 'Gagal memuat data';
    }
}

// Fungsi untuk update tampilan
function updateDisplay(data) {
    const latestFeed = data.feeds[data.feeds.length - 1];
    const temperature = parseFloat(latestFeed.field1);
    const timestamp = new Date(latestFeed.created_at).toLocaleTimeString('id-ID');
    
    // Update nilai suhu
    temperatureValue.textContent = temperature.toFixed(2);
    
    // Update waktu terakhir
    lastUpdate.textContent = `Terakhir update: ${timestamp}`;
    
    // Update status berdasarkan suhu
    if (temperature > 35) {
        statusElement.textContent = '⚠️ SUHU TINGGI! Perlu perhatian';
        statusElement.className = 'status danger';
        temperatureValue.style.color = '#e74c3c';
    } else if (temperature > 30) {
        statusElement.textContent = '🌡️ Suhu agak tinggi';
        statusElement.className = 'status warning';
        temperatureValue.style.color = '#f39c12';
    } else {
        statusElement.textContent = '✅ Suhu normal';
        statusElement.className = 'status normal';
        temperatureValue.style.color = '#2c3e50';
    }
    
    // Update chart
    updateChart(data.feeds);
}

// Fungsi untuk update chart
function updateChart(feeds) {
    const temperatures = feeds.map(feed => parseFloat(feed.field1));
    const timestamps = feeds.map(feed => {
        const date = new Date(feed.created_at);
        return date.toLocaleTimeString('id-ID', { 
            hour: '2-digit', 
            minute: '2-digit',
            second: '2-digit' 
        });
    });
    
    temperatureChart.data.labels = timestamps;
    temperatureChart.data.datasets[0].data = temperatures;
    temperatureChart.update();
}

// Fungsi untuk update status koneksi
function updateConnectionStatus(connected) {
    if (connected) {
        connectionStatus.textContent = 'Online';
        connectionStatus.style.color = '#27ae60';
    } else {
        connectionStatus.textContent = 'Offline';
        connectionStatus.style.color = '#e74c3c';
    }
}

// Fungsi untuk format waktu update interval
function formatUpdateInterval(ms) {
    const seconds = ms / 1000;
    return `Setiap ${seconds} detik`;
}

// Event listener untuk tombol refresh (dengan pengecekan)
if (refreshBtn) {
    refreshBtn.addEventListener('click', () => {
        fetchTemperatureData();
        refreshBtn.textContent = 'Memuat...';
        refreshBtn.disabled = true;
        
        setTimeout(() => {
            refreshBtn.textContent = '🔄 Refresh Data';
            refreshBtn.disabled = false;
        }, 2000);
    });
}

// Auto-refresh setiap interval
setInterval(fetchTemperatureData, UPDATE_INTERVAL);

// Inisialisasi
document.addEventListener('DOMContentLoaded', () => {
    if (updateInterval) {
        updateInterval.textContent = formatUpdateInterval(UPDATE_INTERVAL);
    }
    
    fetchTemperatureData();
    
    console.log('IoT Temperature Monitor initialized');
    console.log('Channel ID:', THINGSPEAK_CHANNEL_ID);
});