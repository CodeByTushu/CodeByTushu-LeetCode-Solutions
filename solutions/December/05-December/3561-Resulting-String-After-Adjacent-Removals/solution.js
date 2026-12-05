/**
 * Problem: LeetCode 3561 - Resulting String After Adjacent Removals
 * Difficulty: Medium
 * Language: JavaScript
 * Author: CodeByTushu
 */
/**
 * @param {string} s
 * @return {string}
 */
var resultingString = function(s) {
    const stack = [];
    for (let i = 0; i < s.length; i++) {
        const ch = s[i];
        if (stack.length > 0) {
            const diff = Math.abs(stack[stack.length - 1].charCodeAt(0) - ch.charCodeAt(0));
            if (diff === 1 || diff === 25) {
                stack.pop();
                continue;
            }
        }
        stack.push(ch);
    }
    return stack.join("");
};
