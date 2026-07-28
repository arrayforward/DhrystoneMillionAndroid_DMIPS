package com.example.dmips;

import android.annotation.SuppressLint;
import android.os.Build;
import android.os.Bundle;
import android.os.Handler;
import android.os.Looper;
import android.widget.Button;
import android.widget.TextView;

import androidx.appcompat.app.AppCompatActivity;

import java.util.ArrayList;
import java.util.List;
import java.util.Locale;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;

public class MainActivity extends AppCompatActivity {

    private TextView tvCpuInfo;
    private TextView tvPerCoreResult;
    private TextView tvTotalResult;
    private TextView tvStatus;
    private Button btnRun;

    private final ExecutorService executor = Executors.newSingleThreadExecutor();
    private final Handler mainHandler = new Handler(Looper.getMainLooper());

    private static final int RUNS_PER_CORE = 2;
    private static final long DURATION_SECONDS = 1;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);

        tvCpuInfo = findViewById(R.id.tv_cpu_info);
        tvPerCoreResult = findViewById(R.id.tv_single_result);
        tvTotalResult = findViewById(R.id.tv_multi_result);
        tvStatus = findViewById(R.id.tv_status);
        btnRun = findViewById(R.id.btn_single);

        btnRun.setText("Run Benchmark");
        tvCpuInfo.setText(buildCpuInfo());

        findViewById(R.id.btn_multi).setOnClickListener(v -> runFullBenchmark());
        btnRun.setOnClickListener(v -> runFullBenchmark());
    }

    private String buildCpuInfo() {
        StringBuilder sb = new StringBuilder();
        sb.append("ABI: ").append(Build.SUPPORTED_ABIS[0]).append("\n");
        try {
            int cores = DhrystoneJNI.getCpuCoreCount();
            sb.append("CPU Cores: ").append(cores);
        } catch (Exception e) {
            sb.append("CPU Cores: unknown");
        }
        return sb.toString();
    }

    @SuppressLint("SetTextI18n")
    private void runFullBenchmark() {
        btnRun.setEnabled(false);
        findViewById(R.id.btn_multi).setEnabled(false);
        tvPerCoreResult.setText("");
        tvTotalResult.setText("");

        executor.execute(() -> {
            try {
                int numCores = DhrystoneJNI.getCpuCoreCount();
                List<Double> coreResults = new ArrayList<>();
                StringBuilder perCoreText = new StringBuilder();

                for (int core = 0; core < numCores; core++) {
                    double lastResult = 0;

                    for (int run = 0; run < RUNS_PER_CORE; run++) {
                        final int c = core;
                        final int r = run;
                        mainHandler.post(() ->
                            tvStatus.setText("Core " + c + " / " + (numCores - 1)
                                + "  run " + (r + 1) + " / " + RUNS_PER_CORE + " ..."));

                        lastResult = DhrystoneJNI.runDhrystoneOnCore(core, DURATION_SECONDS);
                    }

                    coreResults.add(lastResult);

                    perCoreText.append(String.format(Locale.US,
                        "Core %d: %.2f DMIPS\n", core, lastResult));

                    final String text = perCoreText.toString();
                    mainHandler.post(() -> tvPerCoreResult.setText(text));
                }

                double total = 0;
                for (double v : coreResults) total += v;

                final String totalStr = String.format(Locale.US, "%.2f DMIPS (all cores sum)", total);
                final String statusStr = "Complete  |  "
                    + coreResults.size() + " cores";
                final String perCoreStr = perCoreText.toString();

                mainHandler.post(() -> {
                    tvPerCoreResult.setText(perCoreStr);
                    tvTotalResult.setText(totalStr);
                    tvStatus.setText(statusStr);
                    btnRun.setEnabled(true);
                    findViewById(R.id.btn_multi).setEnabled(true);
                });

            } catch (Exception e) {
                mainHandler.post(() -> {
                    tvStatus.setText("Error: " + e.getMessage());
                    btnRun.setEnabled(true);
                    findViewById(R.id.btn_multi).setEnabled(true);
                });
            }
        });
    }

    @Override
    protected void onDestroy() {
        super.onDestroy();
        executor.shutdownNow();
    }
}
