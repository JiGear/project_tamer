import { spawn } from 'node:child_process';

export function requiredConfig(config, key) {
  if (!config[key]) throw new Error(`runner.config.json is missing "${key}". Copy runner.config.example.json, fill it, then rerun.`);
  return config[key];
}

export function spawnChecked(command, args, cwd) {
  console.log(`Executing: ${JSON.stringify([command, ...args])}`);
  return new Promise((resolve, reject) => {
    const child = spawn(command, args, { cwd, stdio: 'inherit', windowsHide: true });
    child.on('error', (error) => reject(new Error(`Could not start ${command}: ${error.message}`)));
    child.on('exit', (code) => code === 0 ? resolve() : reject(new Error(`${command} exited with code ${code}`)));
  });
}
