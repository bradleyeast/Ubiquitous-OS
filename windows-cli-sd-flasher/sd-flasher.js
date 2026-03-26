#!/usr/bin/env node

const inquirer = require('inquirer');
const drivelist = require('drivelist');
const fs = require('fs-extra');
const { exec } = require('child_process');

async function main() {
  console.log('Windows CLI SD Card Flasher');
  const drives = await drivelist.list();
  const removable = drives.filter(d => d.isRemovable && d.isUSB);
  if (removable.length === 0) {
    console.log('No removable SD cards detected.');
    process.exit(1);
  }
  const choices = removable.map((d, i) => ({
    name: `${d.device} (${d.description}) [${d.size/(1024*1024*1024)} GB]`,
    value: d.device
  }));
  const { device } = await inquirer.prompt({
    type: 'list',
    name: 'device',
    message: 'Select the SD card to flash:',
    choices
  });
  const { image } = await inquirer.prompt({
    type: 'input',
    name: 'image',
    message: 'Enter the path to the OS image (.img):',
    validate: p => fs.existsSync(p) || 'File does not exist.'
  });
  const { confirm } = await inquirer.prompt({
    type: 'confirm',
    name: 'confirm',
    message: `All data on ${device} will be erased. Continue?`,
    default: false
  });
  if (!confirm) {
    console.log('Aborted.');
    process.exit(0);
  }
  // Format SD card (FAT32)
  console.log('Formatting SD card...');
  exec(`format ${device} /FS:FAT32 /Q /Y`, { windowsHide: true }, (err, stdout, stderr) => {
    if (err) {
      console.error('Formatting failed:', stderr);
      process.exit(1);
    }
    // Write image
    console.log('Writing image to SD card...');
    exec(`dd if="${image}" of=${device} bs=4M --progress`, { windowsHide: true }, (err2, stdout2, stderr2) => {
      if (err2) {
        console.error('Image write failed:', stderr2);
        process.exit(1);
      }
      console.log('SD card flashed successfully!');
    });
  });
}

main();
