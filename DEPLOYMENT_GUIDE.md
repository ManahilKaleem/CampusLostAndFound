# Campus Lost & Found — deployment package

This package keeps the existing Linked List, Circular Queue, Stack, API routes and application workflows. The backend has been prepared for a Linux Docker host such as Render.

## What was made deployment-ready

- Server binds to `0.0.0.0` and reads the hosting port from `PORT`.
- JSON storage directory is configurable with `DATA_DIR` for a persistent disk.
- CORS accepts exact origins listed in `CORS_ORIGINS` (comma-separated).
- Password hashing and secure random generation use OpenSSL PBKDF2-HMAC-SHA256 / RAND_bytes. PBKDF2 settings remain 310,000 iterations and 32-byte SHA-256 output, compatible with the existing BCrypt PBKDF2 implementation.
- Linux-compatible local-time calls are used while retaining Windows support.
- First admin can be provisioned from private environment variables, without an interactive terminal prompt.
- A Dockerfile, entrypoint and Render Blueprint are included. The Blueprint provisions a persistent disk; this requires a paid Render instance that supports disks.

## Backend environment variables

Set these in the hosting provider's private environment settings:

- `HOST=0.0.0.0`
- `PORT=10000` (or the port assigned by the host)
- `DATA_DIR=/var/data`
- `CORS_ORIGINS=https://YOUR-FRONTEND-DOMAIN`
- `ADMIN_USERNAME=your-admin-username`
- `ADMIN_PASSWORD=a-strong-unique-password`
- `ADMIN_FULL_NAME=Administrator`
- `ADMIN_EMAIL=your-admin-email`

Do not put real credentials in source code, GitHub, or this guide. If an `admins.json` already exists on the persistent disk, it is retained and the environment bootstrap is not used.

## Frontend deployment

Build the frontend with `Frontend/` as the project root. Set this build-time environment variable to the deployed backend URL:

`VITE_API_BASE_URL=https://YOUR-BACKEND-HOST`

Then redeploy the existing Vercel frontend project. Its public URL remains the single link shared with visitors. Add that exact Vercel origin to backend `CORS_ORIGINS`.

## Important deployment note

The source package is deployment-prepared, not automatically deployed. A live backend URL, frontend redeployment and end-to-end verification require access to the hosting provider account. Never share provider passwords in chat.
