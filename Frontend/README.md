# Campus Lost & Found — Frontend

React + TypeScript + Vite frontend for the existing C++ Campus Lost & Found backend.

## Run locally

1. Install Node.js (LTS) if it is not already installed.
2. Open this folder in VS Code.
3. Open the VS Code terminal and run:

```bash
npm install
```

4. Copy `.env.example` to `.env` and confirm:

```env
VITE_API_BASE_URL=http://127.0.0.1:8080
```

5. Start the frontend:

```bash
npm run dev
```

Open `http://localhost:8081`.

## Build

```bash
npm run build
```

## Existing backend endpoints

The frontend calls the endpoint paths supplied for this project. It does not create a backend or database.

## IMPORTANT: verify the C++ API contract before final integration

The endpoint paths are configured, but the exact JSON request/response contracts were not included in the supplied frontend brief. Before relying on the forms and admin authentication, compare `src/services/api.ts` and the form payloads with the actual C++ `ApiServer.cpp`, `AuthManager.cpp`, `ItemManager.cpp`, and `ClaimManager.cpp`.

In particular, verify:
- Login request property names and returned session-token property.
- Whether the backend expects `Authorization: Bearer <token>` or a different session header.
- Public claim submission field names and required fields.
- Item create/update JSON property names and accepted status values.
- Response envelope shapes for item, claim, activity and dashboard endpoints.

The API adapter accepts common array response envelopes (`items`, `claims`, `activities`, or `data`) but should be adjusted to the exact backend response if different.

## Security notes

- Admin token is held in `sessionStorage` and cleared on logout or unauthorized response. Confirm this matches the backend session design.
- Never put admin credentials in frontend source or `.env`.
- The backend must enforce authorization and must exclude private claimant/reporter data from public responses. Frontend hiding is not a security boundary.
- Configure CORS on the C++ server for `http://localhost:8081` during local development.
- Production deployment requires HTTPS, a deployed API URL, correct CORS origin, and persistent backend storage.

## Images

The homepage uses decorative campus photography from Unsplash. These are visual assets only; they are not item records or evidence of actual belongings.
