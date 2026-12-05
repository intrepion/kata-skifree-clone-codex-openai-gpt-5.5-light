# Slope Free authored coverage

From the repository root with Node 24 and Python 3:

```sh
npm ci --ignore-scripts
npm ci --prefix .github/test-fixtures/slope-free-coverage --ignore-scripts
npm exec -- playwright install --only-shell chromium
node .github/test-fixtures/slope-free-coverage/report.cjs
```

The opt-in Istanbul report runs the HTTP suite plus two regression cases in
headless Chromium over localhost, instrumenting the only authored runtime
module in a temporary directory. It does not run in existing CI or add a gate.
