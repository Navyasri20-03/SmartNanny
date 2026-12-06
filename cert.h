// cert.h — Paste your Ubuntu-generated TLS certificate and key here.
//
// Generate on Ubuntu with ONE command:
//   openssl req -x509 -newkey ec -pkeyopt ec_paramgen_curve:P-256 \
//     -keyout key.pem -out cert.pem -days 3650 -nodes \
//     -subj "/CN=SmartNanny/O=SmartNanny"
//
// Then:
//   cat cert.pem   <-- paste contents into SERVER_CERT below
//   cat key.pem    <-- paste contents into SERVER_KEY below
//
// The browser will show "Not private" on first visit.
// Click: Advanced -> Proceed to <IP> (unsafe)  -- one time only.

#ifndef CERT_H
#define CERT_H

// ── Replace the placeholder below with your actual cert.pem contents ──────────
const char SERVER_CERT[] = R"EOF(
-----BEGIN CERTIFICATE-----
MIIBwDCCAWagAwIBAgIUVhqULT9QYI+vWxLc0uoyIJVF+XEwCgYIKoZIzj0EAwIw
KjETMBEGA1UEAwwKU21hcnROYW5ueTETMBEGA1UECgwKU21hcnROYW5ueTAeFw0y
NjA4MjYwODQwMzFaFw0zNjA4MjMwODQwMzFaMCoxEzARBgNVBAMMClNtYXJ0TmFu
bnkxEzARBgNVBAoMClNtYXJ0TmFubnkwWTATBgcqhkjOPQIBBggqhkjOPQMBBwNC
AARtKB1csP2fyom7/gLQPkrixQBSLpB/7WNq6xI2EXVWj6uY+CO00Wa5Jia1mqj+
7bzAG4KroppQZJvVCu7bxBEso2owaDAdBgNVHQ4EFgQU2Drot0zPe/UL6V/Y2EpH
CQt6a+swHwYDVR0jBBgwFoAU2Drot0zPe/UL6V/Y2EpHCQt6a+swDwYDVR0TAQH/
BAUwAwEB/zAVBgNVHREEDjAMggpTbWFydE5hbm55MAoGCCqGSM49BAMCA0gAMEUC
ICpJC+xr9bRDmth7B3FBqz3p/m2y/pZoCo5tFtOQEGwuAiEAoQeyuoCDXkxigxnR
m6ZS1sxRqxkbzRu7hqQDSGXqkvo=
-----END CERTIFICATE-----
)EOF";

// ── Replace the placeholder below with your actual key.pem contents ───────────
const char SERVER_KEY[] = R"EOF(
-----BEGIN PRIVATE KEY-----
MIGHAgEAMBMGByqGSM49AgEGCCqGSM49AwEHBG0wawIBAQQgBWFp0dbkvTw4o6Pa
l2VTxlBFVW+loW+v7Br1janljC+hRANCAARtKB1csP2fyom7/gLQPkrixQBSLpB/
7WNq6xI2EXVWj6uY+CO00Wa5Jia1mqj+7bzAG4KroppQZJvVCu7bxBEs
-----END PRIVATE KEY-----
)EOF";

#endif // CERT_H
