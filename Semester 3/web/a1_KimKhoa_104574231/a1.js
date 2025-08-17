/*********************************************************************************
* WEB322 – Assignment 1
* I declare that this assignment is my own work in accordance with Seneca Academic Policy.
* No part of this assignment has been copied manually or electronically from any other source
* (including web sites, GPT) or distributed to other students.
*
* Name: Kim Khoa Nguyen
* Student ID: 104574231
* Date: November 11, 2024
*
********************************************************************************/

const readline = require('readline');
const fs = require('fs');

const rl = readline.createInterface({
    input: process.stdin,
    output: process.stdout
});

rl.question('Do you wish to process a File (f) or directory (d): ', (answer) => {
    if (answer === 'f') {
        rl.question('File: ', (file) => {
            processFile(file);
            rl.close();
        });
    } else if (answer === 'd') {
        rl.question('Directory: ', (directory) => {
            processDirectory(directory);
            rl.close();
        });
    } else {
        console.log('Invalid Selection');
        rl.close();
    }
});

function processFile(file) {
    fs.readFile(file, 'utf8', (err, data) => {
        if (err) {
            return console.log(err.message);
        }

        const lines = data.split('\n');
        const numLines = lines.length;
        const words = data.split(/\s+/);
        const numWords = words.length;
        const numChars = data.length;
        const letterFrequency = {};
        const wordFrequency = {};

        for (let char of data.toLowerCase()) {
            if (/[a-z]/.test(char)) {
                letterFrequency[char] = (letterFrequency[char] || 0) + 1;
            }
        }

        for (let word of words) {
            word = word.toLowerCase().replace(/[^\w]/g, '');
            if (word) {
                wordFrequency[word] = (wordFrequency[word] || 0) + 1;
            }
        }

        console.log(`-------------------------------------`);
        console.log(`Processing file: ${file}...`);
        console.log(`Number of lines: ${numLines}`);
        console.log(`Number of words: ${numWords}`);
        console.log(`Number of characters: ${numChars}`);
        console.log('Letter frequency:', letterFrequency);
        console.log('Word frequency:', wordFrequency);
    });
}

function processDirectory(directory) {
    fs.readdir(directory, (err, files) => {
        if (err) {
            return console.log(err.message);
        }

        let totalSize = 0;
        let fileCount = 0;

        const txtFiles = files.filter(file => file.endsWith('.txt')).sort().reverse();

        txtFiles.forEach(file => {
            fileCount++;
            const filePath = directory.endsWith('/') ? directory + file : directory + '/' + file;
            const stats = fs.statSync(filePath);
            totalSize += stats.size;
            processFile(filePath);
        });

        console.log(`-------------------------------------`);
        console.log(`Processing directory: ${directory}...`);
        console.log(`Total number of files: ${fileCount}`);
        console.log(`Total size of files: ${totalSize} bytes`);
    });
}
